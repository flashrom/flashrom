/*
 * SPDX-License-Identifier: GPL-2.0-only
 * SPDX-FileCopyrightText: 2011-2012 Stefan Tauner
 */

#include <stdint.h>
#include <stdlib.h>
#include "platform/string.h"
#include "spi.h"
#include "chipdrivers.h"
#include "helpers.h"
#include "log.h"

static int spi_sfdp_read_sfdp_chunk(struct flashctx *flash, uint32_t address, uint8_t *buf, int len)
{
	int i, ret;
	uint8_t *newbuf;
	const unsigned char cmd[JEDEC_SFDP_OUTSIZE] = {
		JEDEC_SFDP,
		(address >> 16) & 0xff,
		(address >> 8) & 0xff,
		(address >> 0) & 0xff,
		/* FIXME: the following dummy byte explodes on some programmers.
		 * One workaround is to read the dummy byte
		 * instead and discard its value.
		 */
		0
	};
	msg_cspew("%s: addr=0x%"PRIx32", len=%d, data:\n", __func__, address, len);
	newbuf = malloc(len + 1);
	if (!newbuf)
		return SPI_PROGRAMMER_ERROR;
	ret = spi_send_command(flash, sizeof(cmd) - 1, len + 1, cmd, newbuf);
	memmove(buf, newbuf + 1, len);
	free(newbuf);
	if (ret)
		return ret;
	for (i = 0; i < len; i++)
		msg_cspew(" 0x%02x", buf[i]);
	msg_cspew("\n");
	return 0;
}

static int spi_sfdp_read_sfdp(struct flashctx *flash, uint32_t address, uint8_t *buf, int len)
{
	/* FIXME: There are different upper bounds for the number of bytes to
	 * read on the various programmers (even depending on the rest of the
	 * structure of the transaction). 2 is a safe bet. */
	int maxstep = 2;
	int ret = 0;
	while (len > 0) {
		int step = min(len, maxstep);
		ret = spi_sfdp_read_sfdp_chunk(flash, address, buf, step);
		if (ret)
			return ret;
		address += step;
		buf += step;
		len -= step;
	}
	return ret;
}

struct sfdp_tbl_hdr {
	uint8_t id;
	uint8_t id_msb;
	uint8_t v_minor;
	uint8_t v_major;
	uint8_t len;
	uint32_t ptp; /* 24b pointer */
};

static int sfdp_add_uniform_eraser(struct flashchip *chip, uint8_t opcode, uint32_t block_size)
{
	int i;
	uint32_t total_size = chip->total_size * KiB;
	enum block_erase_func erasefn = spi25_get_erasefn_from_opcode(opcode);

	if (erasefn == NO_BLOCK_ERASE_FUNC || total_size == 0 || block_size == 0 ||
	    total_size % block_size != 0) {
		msg_cdbg("%s: invalid input, please report to "
			 "flashrom@flashrom.org\n", __func__);
		return 1;
	}

	for (i = 0; i < NUM_ERASEFUNCTIONS; i++) {
		struct block_eraser *eraser = &chip->block_erasers[i];
		/* Check for duplicates (including (some) non-uniform ones). */
		if (eraser->eraseblocks[0].size == block_size &&
		    eraser->block_erase == erasefn) {
			msg_cdbg2("  Tried to add a duplicate block eraser: "
				  "%"PRId32" x %"PRId32" B with opcode 0x%02x.\n",
				  total_size/block_size, block_size, opcode);
			return 1;
		}
		if (eraser->eraseblocks[0].size != 0 ||
		    eraser->block_erase != NO_BLOCK_ERASE_FUNC) {
			msg_cspew("  Block Eraser %d is already occupied.\n",
				  i);
			continue;
		}

		eraser->block_erase = erasefn;
		eraser->eraseblocks[0].size = block_size;
		eraser->eraseblocks[0].count = total_size/block_size;
		msg_cdbg2("  Block eraser %d: %"PRId32" x %"PRId32" B with opcode "
			  "0x%02x\n", i, total_size/block_size, block_size,
			  opcode);
		return 0;
	}
	msg_cinfo("%s: Not enough space to store another eraser (i=%d)."
		  " Please report this at flashrom@flashrom.org\n",
		  __func__, i);
	return 1;
}

static int compare_erasers(const void *aptr, const void *bptr)
{
	const struct block_eraser *a = aptr;
	const struct block_eraser *b = bptr;

	/* unused erasers, sort last */
	if (a->block_erase == NO_BLOCK_ERASE_FUNC)
		return 1;
	if (b->block_erase == NO_BLOCK_ERASE_FUNC)
		return -1;
	/* sort by block size, ascending */
	if (a->eraseblocks[0].size != b->eraseblocks[0].size)
		return ((int) a->eraseblocks[0].size) - ((int) b->eraseblocks[0].size);
	/* same size (3-Byte and native 4-Byte opcode), keep a fixed order */
	return ((int) a->block_erase) - ((int) b->block_erase);
}

static void sfdp_sort_erasers(struct flashchip *chip)
{
	int j;

	/* Sort block erasers in ascending order by size; this is required
	 * for erase logic, see erasure_layout.c */
	qsort(chip->block_erasers, NUM_ERASEFUNCTIONS,
		sizeof(chip->block_erasers[0]), compare_erasers);
	for (j = 0; j < NUM_ERASEFUNCTIONS; j++) {
		const struct block_eraser *eraser = &chip->block_erasers[j];
		msg_cdbg2("  Sorted eraser #%u: %"PRId32" x %"PRId32" B\n",
			j,
			eraser->eraseblocks[0].count,
			eraser->eraseblocks[0].size);
	}
}

/* Takes the 4-Byte address mode handling from the 16th double word (JESD216H 6.4.19). */
static int sfdp_fill_4ba_feature_flags(struct flashchip *chip, const uint8_t *buf, uint16_t len)
{
	uint32_t tmp32;
	uint8_t methods;

	if (len < 16 * 4) {
		msg_cdbg("Flash chip size is bigger than what 3-Byte addressing "
			 "can access and the table does not describe 4-Byte "
			 "addressing.\n");
		return 1;
	}

	/* 16. double word */
	tmp32 =  ((unsigned int)buf[(4 * 15) + 0]);
	tmp32 |= ((unsigned int)buf[(4 * 15) + 1]) << 8;
	tmp32 |= ((unsigned int)buf[(4 * 15) + 2]) << 16;
	tmp32 |= ((unsigned int)buf[(4 * 15) + 3]) << 24;

	/* Bits 0-3 of the enter (31:24) and exit (23:14) fields name the same
	 * method, only use methods that can be both entered and exited. */
	methods = (tmp32 >> 24) & (tmp32 >> 14) & 0xf;

	if (methods & BIT(0)) {
		chip->feature_bits |= FEATURE_4BA_ENTER;
		msg_cdbg2("  4-Byte address mode is entered with 0xb7.\n");
	} else if (methods & BIT(1)) {
		chip->feature_bits |= FEATURE_4BA_ENTER_WREN;
		msg_cdbg2("  4-Byte address mode is entered with WREN and 0xb7.\n");
	} else if (methods & BIT(3)) {
		chip->feature_bits |= FEATURE_4BA_ENTER_EAR7;
		msg_cdbg2("  4-Byte address mode is entered with bit 7 of the bank register.\n");
	}

	if (methods & BIT(3)) {
		chip->feature_bits |= FEATURE_4BA_EAR_1716;
		msg_cdbg2("  Bank register is written with 0x17.\n");
	} else if (methods & BIT(2)) {
		chip->feature_bits |= FEATURE_4BA_EAR_C5C8;
		msg_cdbg2("  Extended address register is written with 0xc5.\n");
	}

	if (!(methods & 0xf)) {
		msg_cdbg("Flash chip size is bigger than what 3-Byte addressing "
			 "can access and no supported 4-Byte address method is "
			 "described.\n");
		return 1;
	}

	return 0;
}

/*
 * Takes the native 4-Byte address instructions from the 1st double word (JESD216H 6.7.3)
 * and the erase instructions from the 2nd (JESD216H 6.7.4), sized by the erase types
 * of the JEDEC flash parameter table.
 */
static void sfdp_fill_4ba_instructions(struct flashchip *chip, const uint8_t *buf, uint16_t len,
				       const uint32_t erase_sizes[4])
{
	uint32_t tmp32;
	uint8_t erase_types;
	int j;

	if (len < 1 * 4) {
		msg_cdbg("Length of the 4-Byte address instruction table is wrong, skipping it.\n");
		return;
	}

	msg_cdbg("Parsing 4-Byte address instruction table... ");
	msg_cdbg2("\n");

	/* 1. double word */
	tmp32 =  ((unsigned int)buf[(4 * 0) + 0]);
	tmp32 |= ((unsigned int)buf[(4 * 0) + 1]) << 8;
	tmp32 |= ((unsigned int)buf[(4 * 0) + 2]) << 16;
	tmp32 |= ((unsigned int)buf[(4 * 0) + 3]) << 24;

	if (tmp32 & BIT(0)) {
		chip->feature_bits |= FEATURE_4BA_READ;
		msg_cdbg2("  Native 4-Byte read (0x13) is supported.\n");
	}
	if (tmp32 & BIT(1)) {
		chip->feature_bits |= FEATURE_4BA_FAST_READ;
		msg_cdbg2("  Native 4-Byte fast read (0x0c) is supported.\n");
	}
	if (tmp32 & BIT(6)) {
		chip->feature_bits |= FEATURE_4BA_WRITE;
		msg_cdbg2("  Native 4-Byte page program (0x12) is supported.\n");
	}

	erase_types = (tmp32 >> 9) & 0xf;
	if (erase_types && len < 2 * 4) {
		msg_cdbg("  Native 4-Byte erase instructions are missing, skipping them.\n");
		erase_types = 0;
	}

	/* 2. double word */
	if (erase_types) {
		tmp32 =  ((unsigned int)buf[(4 * 1) + 0]);
		tmp32 |= ((unsigned int)buf[(4 * 1) + 1]) << 8;
		tmp32 |= ((unsigned int)buf[(4 * 1) + 2]) << 16;
		tmp32 |= ((unsigned int)buf[(4 * 1) + 3]) << 24;
	}

	for (j = 0; j < 4; j++) {
		if (!(erase_types & BIT(j)))
			continue;
		if (erase_sizes[j] == 0) {
			msg_cdbg2("  Erase Type %d has no size in the JEDEC flash parameter "
				  "table, skipping its native 4-Byte instruction.\n", j + 1);
			continue;
		}
		msg_cspew("   Erase Type %d native 4-Byte Opcode: 0x%02x\n", j + 1,
			  (tmp32 >> (8 * j)) & 0xff);
		sfdp_add_uniform_eraser(chip, (tmp32 >> (8 * j)) & 0xff, erase_sizes[j]);
	}
	if (erase_types)
		sfdp_sort_erasers(chip);

	msg_cdbg("done.\n");
}

/* Also fills erase_sizes with the Erase Type sizes, for sfdp_fill_4ba_instructions(). */
static int sfdp_fill_flash(struct flashchip *chip, uint8_t *buf, uint16_t len,
			   uint32_t erase_sizes[4])
{
	uint8_t opcode_4k_erase = 0xFF;
	uint32_t tmp32;
	uint8_t tmp8;
	uint32_t total_size; /* in bytes */
	uint32_t block_size;
	int j;

	msg_cdbg("Parsing JEDEC flash parameter table... ");
	msg_cdbg2("\n");

	/* 1. double word */
	tmp32 =  ((unsigned int)buf[(4 * 0) + 0]);
	tmp32 |= ((unsigned int)buf[(4 * 0) + 1]) << 8;
	tmp32 |= ((unsigned int)buf[(4 * 0) + 2]) << 16;
	tmp32 |= ((unsigned int)buf[(4 * 0) + 3]) << 24;

	tmp8 = (tmp32 >> 17) & 0x3;
	switch (tmp8) {
	case 0x0:
		msg_cdbg2("  3-Byte only addressing.\n");
		break;
	case 0x1:
		msg_cdbg2("  3-Byte (and optionally 4-Byte) addressing.\n");
		break;
	case 0x2:
		msg_cdbg("  4-Byte only addressing (not supported by "
			 "flashrom).\n");
		return 1;
	default:
		msg_cdbg("  Required addressing mode (0x%x) not supported.\n",
			 tmp8);
		return 1;
	}

	msg_cdbg2("  Status register is ");
	if (tmp32 & BIT(3)) {
		msg_cdbg2("volatile and writes to the status register have to "
			  "be enabled with ");
		if (tmp32 & BIT(4)) {
			chip->feature_bits = FEATURE_WRSR_WREN;
			msg_cdbg2("WREN (0x06).\n");
		} else {
			chip->feature_bits = FEATURE_WRSR_EWSR;
			msg_cdbg2("EWSR (0x50).\n");
		}
	} else {
		msg_cdbg2("non-volatile and the standard does not allow "
			  "vendors to tell us whether EWSR/WREN is needed for "
			  "status register writes - assuming EWSR.\n");
			chip->feature_bits = FEATURE_WRSR_EWSR;
		}

	msg_cdbg2("  Write chunk size is ");
	if (tmp32 & BIT(2)) {
		msg_cdbg2("at least 64 B.\n");
		chip->page_size = 64;
		chip->write = SPI_CHIP_WRITE256;
	} else {
		msg_cdbg2("1 B only.\n");
		chip->page_size = 256;
		chip->write = SPI_CHIP_WRITE1;
	}

	if ((tmp32 & 0x3) == 0x1) {
		opcode_4k_erase = (tmp32 >> 8) & 0xFF;
		msg_cspew("  4kB erase opcode is 0x%02x.\n", opcode_4k_erase);
		/* add the eraser later, because we don't know total_size yet */
	} else
		msg_cspew("  4kB erase opcode is not defined.\n");

	/* 2. double word */
	tmp32 =  ((unsigned int)buf[(4 * 1) + 0]);
	tmp32 |= ((unsigned int)buf[(4 * 1) + 1]) << 8;
	tmp32 |= ((unsigned int)buf[(4 * 1) + 2]) << 16;
	tmp32 |= ((unsigned int)buf[(4 * 1) + 3]) << 24;

	if (tmp32 & BIT(31)) {
		msg_cdbg("Flash chip size >= 4 Gb/512 MB not supported.\n");
		return 1;
	}
	total_size = ((tmp32 & 0x7FFFFFFF) + 1) / 8;
	chip->total_size = total_size / KiB;
	msg_cdbg2("  Flash chip size is %d kB.\n", chip->total_size);
	if (total_size > 16 * MiB && sfdp_fill_4ba_feature_flags(chip, buf, len))
		return 1;

	if (opcode_4k_erase != 0xFF)
		sfdp_add_uniform_eraser(chip, opcode_4k_erase, 4 * KiB);

	/* FIXME: double words 3-7 contain unused fast read information */

	if (len == 4 * 4) {
		msg_cdbg("  It seems like this chip supports the preliminary "
			 "Intel version of SFDP, skipping processing of double "
			 "words 3-9.\n");
		goto done;
	}

	/* 8. double word */
	for (j = 0; j < 4; j++) {
		/* 7 double words from the start + 2 bytes for every eraser */
		tmp8 = buf[(4 * 7) + (j * 2)];
		msg_cspew("   Erase Sector Type %d Size: 0x%02x\n", j + 1,
			  tmp8);
		if (tmp8 == 0) {
			msg_cspew("  Erase Sector Type %d is unused.\n", j);
			continue;
		}
		if (tmp8 >= 31) {
			msg_cdbg2("  Block size of erase Sector Type %d (2^%d) "
				 "is too big for flashrom.\n", j, tmp8);
			continue;
		}
		block_size = 1 << (tmp8); /* block_size = 2 ^ field */
		erase_sizes[j] = block_size;

		tmp8 = buf[(4 * 7) + (j * 2) + 1];
		msg_cspew("   Erase Sector Type %d Opcode: 0x%02x\n", j + 1,
			  tmp8);
		sfdp_add_uniform_eraser(chip, tmp8, block_size);
	}

	/* 11. double word (JESD216H 6.4.14) */
	if (len >= 11 * 4 && chip->write == SPI_CHIP_WRITE256) {
		tmp8 = (buf[4 * 10] >> 4) & 0xf;
		/* At least the 64 B from the 1st double word, at most a 4 KiB sector */
		if (tmp8 >= 6 && tmp8 <= 12) {
			chip->page_size = 1 << tmp8;
			msg_cdbg2("  Page size is %u B.\n", chip->page_size);
		} else {
			msg_cdbg2("  Page size of 2^%d B is implausible, using %u B instead.\n",
				  tmp8, chip->page_size);
		}
	}

	sfdp_sort_erasers(chip);

done:
	msg_cdbg("done.\n");
	return 0;
}

static unsigned int bits_to_counter_delay(const uint8_t bits)
{
	unsigned int value = bits & 0xf;

	switch ((bits & (0b11 << 4)) >> 4) {
		case 0b00:
			value *= 1;
			break;
		case 0b01:
			value *= 16;
			break;
		case 0b10:
			value *= 128;
			break;
		case 0b11:
			value *= 1000;
			break;
	}

	return value;
}

static int parse_rpmc_parameter_table(struct flashchip *const chip, const uint8_t *const buf, const uint16_t len)
{
	if (len != 2 * 4) {
		msg_cdbg("Length of RPMC parameter table is wrong, skipping it\n");
		return 1;
	}

	msg_cdbg("Parsing rpmc parameter table...\n");

	// first dword
	uint32_t first_dword =	((unsigned int)buf[(4 * 0) + 0]);
	first_dword |=		((unsigned int)buf[(4 * 0) + 1]) << 8;
	first_dword |=		((unsigned int)buf[(4 * 0) + 2]) << 16;
	first_dword |=		((unsigned int)buf[(4 * 0) + 3]) << 24;

	if ((first_dword & 0b1) != 0) {
		// flash hardening is not supported
		msg_cdbg("Flash Hardening not supported\n");
		goto done;
	}

	chip->feature_bits |= FEATURE_FLASH_HARDENING;

	chip->rpmc_ctx.busy_polling_method = (first_dword & BIT(2)) >> 2;
	msg_cspew("Busy polling method: %u\n", chip->rpmc_ctx.busy_polling_method);

	chip->rpmc_ctx.num_counters = ((first_dword & (0xf << 4)) >> 4) + 1;
	msg_cspew("Number of counters: %u\n", chip->rpmc_ctx.num_counters);

	chip->rpmc_ctx.op1_opcode = (first_dword & (0xff << 8)) >> 8;
	msg_cspew("OP1 opcode: 0x%02x\n", chip->rpmc_ctx.op1_opcode);

	chip->rpmc_ctx.op2_opcode = (first_dword & (0xff << 16)) >> 16;
	msg_cspew("OP2 opcode: 0x%02x\n", chip->rpmc_ctx.op2_opcode);

	chip->rpmc_ctx.update_rate = 5 * (1 << ((first_dword & (0xf << 24)) >> 24));
	msg_cspew("Update rate: %u seconds\n", chip->rpmc_ctx.update_rate);

	// second dword
	uint32_t second_dword =	((unsigned int)buf[(4 * 1) + 0]);
	second_dword |=		((unsigned int)buf[(4 * 1) + 1]) << 8;
	second_dword |=		((unsigned int)buf[(4 * 1) + 2]) << 16;
	second_dword |=		((unsigned int)buf[(4 * 1) + 3]) << 24;

	chip->rpmc_ctx.polling_delay_read_counter_us = bits_to_counter_delay(second_dword & 0xf);
	msg_cspew("Read counter polling delay: %u us\n", chip->rpmc_ctx.polling_delay_read_counter_us);

	chip->rpmc_ctx.polling_short_delay_write_counter_us = bits_to_counter_delay((second_dword >> 8) & 0xf);
	msg_cspew("Write counter short polling delay: %u us\n",
		  chip->rpmc_ctx.polling_short_delay_write_counter_us);

	chip->rpmc_ctx.polling_long_delay_write_counter_us = bits_to_counter_delay((second_dword >> 16) & 0xf) * 1000;
	msg_cspew("Write counter long polling delay: %u us\n",
		  chip->rpmc_ctx.polling_long_delay_write_counter_us);

done:
	msg_cdbg("done.\n");
	return 0;
}

int probe_spi_sfdp(struct flashctx *flash)
{
	int ret = 0;
	uint8_t buf[8];
	uint32_t tmp32;
	uint8_t nph;
	/* need to limit the table loop by comparing i to uint8_t nph hence: */
	uint16_t i;
	struct sfdp_tbl_hdr *hdrs;
	uint8_t *hbuf;
	uint8_t *tbuf;
	/* Erase Type 1-4 block sizes from the JEDEC flash parameter table */
	uint32_t erase_sizes[4] = { 0 };

	if (spi_sfdp_read_sfdp(flash, 0x00, buf, 4)) {
		msg_cdbg("Receiving SFDP signature failed.\n");
		return 0;
	}
	tmp32 = buf[0];
	tmp32 |= ((unsigned int)buf[1]) << 8;
	tmp32 |= ((unsigned int)buf[2]) << 16;
	tmp32 |= ((unsigned int)buf[3]) << 24;

	if (tmp32 != 0x50444653) {
		msg_cdbg2("Signature = 0x%08"PRIx32" (should be 0x50444653)\n", tmp32);
		msg_cdbg("No SFDP signature found.\n");
		return 0;
	}

	if (spi_sfdp_read_sfdp(flash, 0x04, buf, 3)) {
		msg_cdbg("Receiving SFDP revision and number of parameter "
			 "headers (NPH) failed. ");
		return 0;
	}
	msg_cdbg2("SFDP revision = %d.%d\n", buf[1], buf[0]);
	if (buf[1] != 0x01) {
		msg_cdbg("The chip supports an unknown version of SFDP. "
			  "Aborting SFDP probe!\n");
		return 0;
	}
	nph = buf[2];
	msg_cdbg2("SFDP number of parameter headers is %d (NPH = %d).\n",
		  nph + 1, nph);

	/* Fetch all parameter headers, even if we don't use them all (yet). */
	hbuf = malloc((nph + 1) * 8);
	hdrs = malloc((nph + 1) * sizeof(*hdrs));
	if (hbuf == NULL || hdrs == NULL ) {
		msg_gerr("Out of memory!\n");
		goto cleanup_hdrs;
	}
	if (spi_sfdp_read_sfdp(flash, 0x08, hbuf, (nph + 1) * 8)) {
		msg_cdbg("Receiving SFDP parameter table headers failed.\n");
		goto cleanup_hdrs;
	}

	for (i = 0; i <= nph; i++) {
		uint16_t len;
		hdrs[i].id = hbuf[(8 * i) + 0];
		hdrs[i].v_minor = hbuf[(8 * i) + 1];
		hdrs[i].v_major = hbuf[(8 * i) + 2];
		hdrs[i].len = hbuf[(8 * i) + 3];
		hdrs[i].ptp = hbuf[(8 * i) + 4];
		hdrs[i].ptp |= ((unsigned int)hbuf[(8 * i) + 5]) << 8;
		hdrs[i].ptp |= ((unsigned int)hbuf[(8 * i) + 6]) << 16;
		hdrs[i].id_msb = hbuf[(8 * i) + 7];
		msg_cdbg2("\nSFDP parameter table header %d/%d:\n", i, nph);
		msg_cdbg2("  ID 0x%02x, version %d.%d\n", hdrs[i].id,
			  hdrs[i].v_major, hdrs[i].v_minor);
		len = hdrs[i].len * 4;
		tmp32 = hdrs[i].ptp;
		msg_cdbg2("  Length %d B, Parameter Table Pointer 0x%06"PRIx32"\n",
			  len, tmp32);

		if (tmp32 + len >= (1 << 24)) {
			msg_cdbg("SFDP Parameter Table %d supposedly overflows "
				  "addressable SFDP area. This most\nprobably "
				  "indicates a corrupt SFDP parameter table "
				  "header. Skipping it.\n", i);
			continue;
		}

		tbuf = malloc(len);
		if (tbuf == NULL) {
			msg_gerr("Out of memory!\n");
			goto cleanup_hdrs;
		}
		if (spi_sfdp_read_sfdp(flash, tmp32, tbuf, len)){
			msg_cdbg("Fetching SFDP parameter table %d failed.\n",
				 i);
			free(tbuf);
			continue;
		}
		msg_cspew("  Parameter table contents:\n");
		for (tmp32 = 0; tmp32 < len; tmp32++) {
			if ((tmp32 % 8) == 0) {
				msg_cspew("    0x%04"PRIx32": ", tmp32);
			}
			msg_cspew(" %02x", tbuf[tmp32]);
			if ((tmp32 % 8) == 7) {
				msg_cspew("\n");
				continue;
			}
			if ((tmp32 % 8) == 3) {
				msg_cspew(" ");
				continue;
			}
		}
		msg_cspew("\n");

		if (i == 0) {
			if (hdrs[i].id != 0) {
				msg_cerr("ID of the mandatory JEDEC SFDP "
					  "parameter table is not 0 as demanded "
					  "by JESD216.\n");
			} else if (hdrs[i].v_major != 0x01) {
				msg_cdbg("The chip contains an unknown "
					 "version of the JEDEC flash "
					 "parameters table (Version: %u.%u), skipping it.\n",
					 hdrs[i].v_major, hdrs[i].v_minor);
			} else if (len != 4 * 4 && len < 9 * 4) {
				msg_cdbg("Length of the mandatory JEDEC SFDP "
					 "parameter table is wrong (%d B), "
					 "skipping it.\n", len);
			} else if (sfdp_fill_flash(flash->chip, tbuf, len, erase_sizes) == 0) {
				ret = 1;
			}
		} else {
			/* TODO: implement parsing for other pages */
			switch (hdrs[i].id){
				case 0x03: /* RPMC parameter table as specified in JESD260 */
					if (hdrs[i].v_major != 0x01 || hdrs[i].v_minor != 0x0) {
						msg_cdbg("The chip contains an unknown "
							 "version of the JEDEC RPMC "
							 "parameters table (Version: %u.%u), skipping it.\n",
							 hdrs[i].v_major, hdrs[i].v_minor);
					} else {
						parse_rpmc_parameter_table(flash->chip, tbuf, len);
					}
					break;
				case 0x84: /* 4-Byte address instruction table (JESD216H 6.7) */
					if (hdrs[i].id_msb != 0xff) {
						msg_cdbg("Support for SFDP Page with ID 0x%02x%02x not "
							 "implemented, skipping it.\n",
							 hdrs[i].id_msb, hdrs[i].id);
					} else if (hdrs[i].v_major != 0x01) {
						msg_cdbg("The chip contains an unknown "
							 "version of the 4-Byte address instruction "
							 "table (Version: %u.%u), skipping it.\n",
							 hdrs[i].v_major, hdrs[i].v_minor);
					} else if (ret && flash->chip->total_size > 16 * KiB) {
						/* Only needed to reach above 16 MiB */
						sfdp_fill_4ba_instructions(flash->chip, tbuf, len, erase_sizes);
					}
					break;
				default:
					msg_cdbg("Support for SFDP Page with ID 0x%02x not implemented"
						 ", skipping it.\n",
						 hdrs[i].id);
					break;
			}
		}

		free(tbuf);
	}

cleanup_hdrs:
	free(hdrs);
	free(hbuf);
	return ret;
}

static uint32_t sfdp_le32(const uint8_t *buf)
{
	return buf[0] | (buf[1] << 8) | (buf[2] << 16) | ((uint32_t)buf[3] << 24);
}

int sfdp_read_summary(struct flashctx *flash, struct sfdp_summary *summary)
{
	uint8_t hdr[16];
	uint8_t bfpt[4 * SFDP_BFPT_MAX_DWORDS];
	unsigned int stored;
	uint32_t ptp;

	memset(summary, 0, sizeof(*summary));

	if (spi_sfdp_read_sfdp(flash, 0x00, hdr, 4))
		return 1;
	if (sfdp_le32(hdr) != 0x50444653)
		return 0;

	/* Revision, NPH and the mandatory first parameter header, which must be the JEDEC basic table 1.x */
	if (spi_sfdp_read_sfdp(flash, 0x04, hdr + 4, sizeof(hdr) - 4) ||
	    hdr[5] != 0x01 || hdr[8] != 0x00 || hdr[10] != 0x01 || (hdr[11] < 9 && hdr[11] != 4))
		return 1;

	summary->rev_minor = hdr[4];
	summary->bfpt_dwords = hdr[11];
	stored = min(hdr[11], SFDP_BFPT_MAX_DWORDS);
	ptp = hdr[12] | (hdr[13] << 8) | (hdr[14] << 16);
	if (spi_sfdp_read_sfdp(flash, ptp, bfpt, stored * 4))
		return 1;

	summary->present = true;
	for (unsigned int i = 0; i < stored; i++)
		summary->bfpt[i] = sfdp_le32(&bfpt[4 * i]);

	msg_cdbg2("SFDP revision 1.%u, basic flash parameter table has %u double words.\n",
		  summary->rev_minor, summary->bfpt_dwords);
	return 0;
}

enum sfdp_verdict sfdp_check_chip(const struct flashchip *chip, const struct sfdp_summary *summary)
{
	const struct sfdp_fingerprint *fp = &chip->sfdp;
	bool specific = false;

	if (!summary->present)
		return fp->support == SFDP_SUPPORTED ? SFDP_CONTRADICTS :
		       fp->support == SFDP_UNSUPPORTED ? SFDP_CONFIRMS : SFDP_NEUTRAL;

	if (fp->support == SFDP_UNSUPPORTED)
		return SFDP_CONTRADICTS;
	specific |= fp->support == SFDP_SUPPORTED;

	/* Density in bits: bits minus one below 4 Gbit, else a power of two */
	const uint32_t density = summary->bfpt[1];
	const uint32_t exponent = density & ~BIT(31);
	const uint64_t bits = !(density & BIT(31)) ? (uint64_t)density + 1 :
			      exponent < 64 ? 1ULL << exponent : 0;
	if (bits / 8 != (uint64_t)chip->total_size * KiB)
		return SFDP_CONTRADICTS;

	if (fp->rev_max) {
		if (summary->rev_minor < fp->rev_min || summary->rev_minor > fp->rev_max)
			return SFDP_CONTRADICTS;
		specific = true;
	}

	if (fp->bfpt_dwords) {
		if (fp->bfpt_dwords != summary->bfpt_dwords)
			return SFDP_CONTRADICTS;
		specific = true;
	}

	for (unsigned int i = 0; i < SFDP_MAX_MATCHES && fp->match[i].dword; i++) {
		const struct sfdp_dword_match *m = &fp->match[i];
		if (m->dword > min(summary->bfpt_dwords, SFDP_BFPT_MAX_DWORDS) ||
		    (summary->bfpt[m->dword - 1] & m->mask) != m->value)
			return SFDP_CONTRADICTS;
		specific = true;
	}

	return specific ? SFDP_CONFIRMS : SFDP_NEUTRAL;
}
