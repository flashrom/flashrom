/*
 * SPDX-License-Identifier: GPL-2.0-only
 * SPDX-FileCopyrightText: 2025 Google LLC
 */

#include "lifecycle.h"
#include "helpers.h"
#include "edi.h"

/*
 * This test does probing based on linux_spi programmer, and therefore the test
 * runs only when linux_spi programmer is enabled.
 * The test is emulation only, and not making any calls to real hardware.
*/
#if CONFIG_LINUX_SPI == 1

/*
 * These numbers represent how many times the given opcode should be sent to the chip.
 *
 * Probing has a caching mechanism, which tries to cache the ID response from the chip,
 * so that not to request the same info again. So, ideally, this number should be 1:
 * first time opcode is sent, response received and ID is cached. Then any more times
 * the ID is requested by the same opcode, ID can be taken from cache without hw access.
 *
 * SFDP opcode is sent twice to get the properties from SFDP headers.
 *
 * NOTE: at the moment of writing, caching is skipped in some cases and some opcodes are
 * sent multiple times.
 *
 * TODO: Fix the caching and update assertions for PROBE_COUNT_FOR_ALL_SPI_OPCODES
 */
#define PROBE_COUNT_JEDEC_RDID_3	1
#define PROBE_COUNT_JEDEC_RDID_4	1
#define PROBE_COUNT_AT25F_RDID		1
#define PROBE_COUNT_JEDEC_RES_1		1
#define PROBE_COUNT_JEDEC_RES_2		1
#define PROBE_COUNT_JEDEC_REMS		1
#define PROBE_COUNT_JEDEC_ST_M95_RDID	1
#define PROBE_COUNT_JEDEC_RDID_6	1
#define PROBE_COUNT_JEDEC_SFDP		2
/* Several matches let SFDP choose, which reads the signature once more */
#define PROBE_COUNT_JEDEC_SFDP_SELECT	(PROBE_COUNT_JEDEC_SFDP + 2)

/*
 * This number represents how many times in total a probing opcode is sent to a SPI chip,
 * during the probing operation which goes through the whole flashchips array.
 * opcodes: {9f+3bytes, 9f+4, 15+2, ab+1, ab+2, 90+2, 83+3, 9f+6}
 *
 * Probing has a caching mechanism which tries to cache the ID response from the chip,
 * so that not to request the same info again.
 *
 * NOTE: at the time of writing, in some cases caching is skipped and the number is higher than it could be.
 *
 * TODO: Fix the caching and update assertions for PROBE_COUNT_FOR_ALL_SPI_OPCODES
 */
#define PROBE_COUNT_ALL_SPI_OPCODES ( \
					PROBE_COUNT_JEDEC_RDID_3 + \
					PROBE_COUNT_JEDEC_RDID_4 + \
					PROBE_COUNT_AT25F_RDID + \
					PROBE_COUNT_JEDEC_RES_1 + \
					PROBE_COUNT_JEDEC_RES_2 + \
					PROBE_COUNT_JEDEC_REMS + \
					PROBE_COUNT_JEDEC_ST_M95_RDID + \
					PROBE_COUNT_JEDEC_RDID_6 \
					)

struct probe_io_state {
	unsigned int opcode;

	unsigned int readcount;
	unsigned int writecount;
	unsigned char vendor_id;
	unsigned char vendor_id_ext;
	unsigned char model_id_left_byte;
	unsigned char model_id_right_byte;
	unsigned char model_id_ext_byte1;
	unsigned char model_id_ext_byte2;
	unsigned int opcode_counter;
	unsigned int sfdp_counter;
	unsigned int non_spi25_cmd_counter;
	unsigned int counter;
};

static bool is_probe_opcode(unsigned int opcode)
{
	if (opcode == AT25F_RDID
		|| opcode == JEDEC_RDID
		|| opcode == JEDEC_REMS
		|| opcode == JEDEC_RES
		|| opcode == ST_M95_RDID)
			return true;

	return false;
}

static int probe_handler(void *state, int fd, unsigned long request, va_list args)
{
	if (request == SPI_IOC_MESSAGE(2)) { /* ioctl code for read request */
		struct spi_ioc_transfer* msg = va_arg(args, struct spi_ioc_transfer*);

		/* First message has write array and write count */
		unsigned int writecount = msg[0].len;
		unsigned char *writearr = (unsigned char *)(uintptr_t)msg[0].tx_buf;
		/* Second message has read array and read count */
		unsigned int readcount = msg[1].len;
		unsigned char *readarr = (unsigned char *)(uintptr_t)msg[1].rx_buf;

		struct probe_io_state *probe_state = state;
		unsigned int opcode = writearr[0];

		/* Response for any other opcode (except the one we are emulating) is 0xff */
		memset(readarr, 0xff, readcount);
		if (is_probe_opcode(opcode))
			probe_state->counter++;
		if (opcode == JEDEC_SFDP)
			probe_state->sfdp_counter++;
		if (opcode == EDI_READ)
			probe_state->non_spi25_cmd_counter++;

		/* Detect probing for opcode and number of bytes that we need to emulate. */
		if (opcode == probe_state->opcode
			&& readcount == probe_state->readcount
			&& writecount == probe_state->writecount) {
			/* Emulate successful probing, which means we need to populate read array
			 * with chip vendor ID and model ID. */

			if (readcount <= 2) {
				readarr[0] = probe_state->vendor_id;
				readarr[1] = probe_state->model_id_left_byte;
			} else if (readcount == 3) {
				readarr[0] = probe_state->vendor_id;
				readarr[1] = probe_state->model_id_left_byte;
				readarr[2] = probe_state->model_id_right_byte;
			} else if (readcount == 4) {
				readarr[0] = probe_state->vendor_id;
				readarr[1] = probe_state->vendor_id_ext;
				readarr[2] = probe_state->model_id_left_byte;
				readarr[3] = probe_state->model_id_right_byte;
			} else if (readcount == 6) {
				readarr[0] = probe_state->vendor_id;
				readarr[1] = probe_state->model_id_left_byte;
				readarr[2] = probe_state->model_id_right_byte;
				/* byte at index 3 is unused */
				readarr[4] = probe_state->model_id_ext_byte1;
				readarr[5] = probe_state->model_id_ext_byte2;
			}

			probe_state->opcode_counter++;
		}
	}

	return 0;
}

static char *linux_spi_fgets(void *state, char *buf, int len, FILE *fp)
{
	/* Emulate reading max buffer size from sysfs. */
	const char *max_buf_size = "1048576";

	return memcpy(buf, max_buf_size, min(len, strlen(max_buf_size) + 1));
}

static void print_probing_results(const struct probe_io_state probe_io_state)
{
	printf("Probe opcode 0x%2x, %d bytes, sent to chip %d times\n",
		probe_io_state.opcode, probe_io_state.readcount, probe_io_state.opcode_counter);
	printf("Total count of all probe opcode sent to chip was %d times\n",
		probe_io_state.counter);
	printf("Total count of JEDEC_SFDP 0x%2x sent to chip %d times\n",
		JEDEC_SFDP, probe_io_state.sfdp_counter);
	printf("Total count of EDI_READ 0x%2x sent to chip %d times\n",
		EDI_READ, probe_io_state.non_spi25_cmd_counter);
}

#define MOCK_LINUX_SPI(io_state_ptr) struct io_mock_fallback_open_state linux_spi_fallback_open_state = { \
		.noc = 0,						\
		.paths = { "/dev/null", NULL },				\
		.flags = { O_RDWR },					\
	};								\
	const struct io_mock linux_spi_io = {				\
		.state		= (io_state_ptr),			\
		.iom_fgets	= linux_spi_fgets,			\
		.iom_ioctl	= probe_handler,			\
		.fallback_open_state = &linux_spi_fallback_open_state,	\
	}

void probe_jedec_rdid3_fixed_chipname(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= JEDEC_RDID,
		.readcount		= JEDEC_RDID_INSIZE,
		.writecount		= JEDEC_RDID_OUTSIZE,
		.vendor_id		= 0xEF, /* WINBOND_NEX_ID */
		.model_id_left_byte	= 0x40, /* WINBOND_NEX_W25Q128_V left byte */
		.model_id_right_byte	= 0x18, /* WINBOND_NEX_W25Q128_V right byte */
	};
	MOCK_LINUX_SPI(&probe_io_state);

	const char *expected_matched_names[1] = {"W25Q128.V"};
	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				"W25Q128.V", expected_matched_names, 1);

	print_probing_results(probe_io_state);

	/* Since fixed chip name was given, probing should happen only once, for that name. */
	assert_int_equal(1, probe_io_state.opcode_counter);
	assert_int_equal(1, probe_io_state.counter);
	assert_int_equal(0, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_jedec_rdid3_try_all_flashchips(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= JEDEC_RDID,
		.readcount		= JEDEC_RDID_INSIZE,
		.writecount		= JEDEC_RDID_OUTSIZE,
		.vendor_id		= 0xEF, /* WINBOND_NEX_ID */
		.model_id_left_byte	= 0x40, /* WINBOND_NEX_W25Q128_V left byte */
		.model_id_right_byte	= 0x18, /* WINBOND_NEX_W25Q128_V right byte */
	};
	MOCK_LINUX_SPI(&probe_io_state);

	const char *expected_matched_names[1] = {"W25Q128.V"};
	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				NULL, /* no fixed name, go through all flashchips */
				expected_matched_names, 1);

	print_probing_results(probe_io_state);

	assert_int_equal(probe_io_state.opcode_counter, PROBE_COUNT_JEDEC_RDID_3);
	// FIXME: change to assert_int_equal after caching is fully implemented.
	// At the moment the number of opcode calls are greater than, because not all
	// probing functions are using cache.
	assert_true((probe_io_state.counter >= PROBE_COUNT_ALL_SPI_OPCODES)
		       && (probe_io_state.counter <= flashchips_size));
	assert_int_equal(PROBE_COUNT_JEDEC_SFDP, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_jedec_rdid3_no_matches_found(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= JEDEC_RDID,
		.readcount		= JEDEC_RDID_INSIZE,
		.writecount		= JEDEC_RDID_OUTSIZE,
		/* The values below represent non-existent model, we expect no matches found. */
		.vendor_id		= 0x00,
		.model_id_left_byte	= 0xFF,
		.model_id_right_byte	= 0xFF,
	};
	MOCK_LINUX_SPI(&probe_io_state);

	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				NULL, /* no fixed name, go through all flashchips */
				NULL /* no matched names expected */, 0);

	print_probing_results(probe_io_state);

	/* No matches, but we needed to go through everything to discover that. */
	assert_int_equal(probe_io_state.opcode_counter, PROBE_COUNT_JEDEC_RDID_3);
	// FIXME: change to assert_int_equal after caching is fully implemented.
	// At the moment the number of opcode calls are greater than, because not all
	// probing functions are using cache.
	assert_true((probe_io_state.counter >= PROBE_COUNT_ALL_SPI_OPCODES)
			&& (probe_io_state.counter <= flashchips_size));
	assert_int_equal(PROBE_COUNT_JEDEC_SFDP, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_jedec_res1_fixed_chipname(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= JEDEC_RES,
		.readcount		= JEDEC_RES_INSIZE,
		.writecount		= JEDEC_RES_OUTSIZE,
		/* readarr[0] is used as chip model ID for probe_spi_res1,
		 * unlike other probing functions which use readarr[0] as vendor ID. */
		.vendor_id		= 0x05, /* ST_M25P05_RES */
		.model_id_left_byte	= 0xff, /* Not used for M25P05 */
		.model_id_right_byte	= 0xff, /* Not used for M25P05 */
	};
	MOCK_LINUX_SPI(&probe_io_state);

	const char *expected_matched_names[1] = {"M25P05"};
	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				"M25P05", expected_matched_names, 1);

	print_probing_results(probe_io_state);

	/* Since fixed chip name was given, probing should happen only once, for that name. */
	assert_int_equal(1, probe_io_state.opcode_counter);
	/* probe_spi_res1 tries, in order, RDID, REMS, and if none of these works, RES. */
	assert_int_equal(3, probe_io_state.counter);
	assert_int_equal(0, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_jedec_res1_try_all_flashchips(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= JEDEC_RES,
		.readcount		= JEDEC_RES_INSIZE,
		.writecount		= JEDEC_RES_OUTSIZE,
		/* readarr[0] is used as chip model ID for probe_spi_res1,
		 * unlike other probing functions which use readarr[0] as vendor ID. */
		.vendor_id		= 0x05, /* ST_M25P05_RES */
		.model_id_left_byte	= 0xff, /* Not used for M25P05 */
		.model_id_right_byte	= 0xff, /* Not used for M25P05 */
	};
	MOCK_LINUX_SPI(&probe_io_state);

	const char *expected_matched_names[1] = {"M25P05"};
	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				NULL, /* no fixed name, go through all flashchips */
				expected_matched_names, 1);

	print_probing_results(probe_io_state);

	assert_int_equal(probe_io_state.opcode_counter, PROBE_COUNT_JEDEC_RES_1);
	// FIXME: change to assert_int_equal after caching is fully implemented.
	// At the moment the number of opcode calls are greater than, because not all
	// probing functions are using cache.
	assert_true((probe_io_state.counter >= PROBE_COUNT_ALL_SPI_OPCODES)
		       && (probe_io_state.counter <= flashchips_size));
	assert_int_equal(PROBE_COUNT_JEDEC_SFDP, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_jedec_res1_no_matches_found(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= JEDEC_RES,
		.readcount		= JEDEC_RES_INSIZE,
		.writecount		= JEDEC_RES_OUTSIZE,
		/* The values below represent non-existent chip. */
		.vendor_id		= 0x00,
		.model_id_left_byte	= 0xff,
		.model_id_right_byte	= 0xff,
	};
	MOCK_LINUX_SPI(&probe_io_state);

	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				NULL, /* no fixed name, go through all flashchips */
				NULL, 0);

	print_probing_results(probe_io_state);

	/* No matches, but we need to go through everything to find that out. */
	assert_int_equal(probe_io_state.opcode_counter, PROBE_COUNT_JEDEC_RES_1);
	// FIXME: change to assert_int_equal after caching is fully implemented.
	// At the moment the number of opcode calls are greater than, because not all
	// probing functions are using cache.
	assert_true((probe_io_state.counter >= PROBE_COUNT_ALL_SPI_OPCODES)
		       && (probe_io_state.counter <= flashchips_size));
	assert_int_equal(PROBE_COUNT_JEDEC_SFDP, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_jedec_res2_fixed_chipname(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= JEDEC_RES,
		.readcount		= 2,
		.writecount		= JEDEC_RES_OUTSIZE,
		.vendor_id		= 0x62, /* SANYO_ID */
		.model_id_left_byte	= 0x1E, /* SANYO_LE25FU406B */
		.model_id_right_byte	= 0xff, /* Not used for SANYO_LE25FU406B */
	};
	MOCK_LINUX_SPI(&probe_io_state);

	const char *expected_matched_names[1] = {"LE25FU406B"};
	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				"LE25FU406B", expected_matched_names, 1);

	print_probing_results(probe_io_state);

	/* Since fixed chip name was given, probing should happen only once, for that name. */
	assert_int_equal(1, probe_io_state.opcode_counter);
	assert_int_equal(1, probe_io_state.counter);
	assert_int_equal(0, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_jedec_res2_try_all_flashchips(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= JEDEC_RES,
		.readcount		= 2,
		.writecount		= JEDEC_RES_OUTSIZE,
		.vendor_id		= 0x62, /* SANYO_ID */
		.model_id_left_byte	= 0x1E, /* SANYO_LE25FU406B */
		.model_id_right_byte	= 0xff, /* Not used for SANYO_LE25FU406B */
	};
	MOCK_LINUX_SPI(&probe_io_state);

	const char *expected_matched_names[1] = {"LE25FU406B"};
	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				NULL, /* no fixed name, go through all flashchips */
				expected_matched_names, 1);

	print_probing_results(probe_io_state);

	assert_int_equal(PROBE_COUNT_JEDEC_RES_2, probe_io_state.opcode_counter);
	// FIXME: change to assert_int_equal after caching is fully implemented.
	// At the moment the number of opcode calls are greater than, because not all
	// probing functions are using cache.
	assert_true((probe_io_state.counter >= PROBE_COUNT_ALL_SPI_OPCODES)
		       && (probe_io_state.counter <= flashchips_size));
	assert_int_equal(PROBE_COUNT_JEDEC_SFDP, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_jedec_res2_no_matches_found(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= JEDEC_RES,
		.readcount		= 2,
		.writecount		= JEDEC_RES_OUTSIZE,
		/* The values below represent non-existent chip. */
		.vendor_id		= 0x00,
		.model_id_left_byte	= 0xff,
		.model_id_right_byte	= 0xff,
	};
	MOCK_LINUX_SPI(&probe_io_state);

	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				NULL, /* no fixed name, go through all flashchips */
				NULL, 0);

	print_probing_results(probe_io_state);

	/* No matches, but we need to go through everything to find that out. */
	assert_int_equal(PROBE_COUNT_JEDEC_RES_2, probe_io_state.opcode_counter);
	// FIXME: change to assert_int_equal after caching is fully implemented.
	// At the moment the number of opcode calls are greater than, because not all
	// probing functions are using cache.
	assert_true((probe_io_state.counter >= PROBE_COUNT_ALL_SPI_OPCODES)
		       && (probe_io_state.counter <= flashchips_size));
	assert_int_equal(PROBE_COUNT_JEDEC_SFDP, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_jedec_rdid4_fixed_chipname(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= JEDEC_RDID,
		.readcount		= 4, /* 4 bytes for RDID4 */
		.writecount		= JEDEC_RDID_OUTSIZE,
		.vendor_id		= 0x7F, /* AMIC_ID left byte */
		.vendor_id_ext		= 0x37, /* AMIC_ID right byte */
		.model_id_left_byte	= 0x20, /* AMIC_A25L40PU left byte */
		.model_id_right_byte	= 0x13, /* AMIC_A25L40PU right byte */
	};
	MOCK_LINUX_SPI(&probe_io_state);

	const char *expected_matched_names[1] = {"A25L40PU"};
	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				"A25L40PU", expected_matched_names, 1);

	print_probing_results(probe_io_state);

	/* Since fixed chip name was given, probing should happen only once, for that name. */
	assert_int_equal(1, probe_io_state.opcode_counter);
	assert_int_equal(1, probe_io_state.counter);
	assert_int_equal(0, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_jedec_rdid4_try_all_flashchips(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= JEDEC_RDID,
		.readcount		= 4, /* 4 bytes for RDID4 */
		.writecount		= JEDEC_RDID_OUTSIZE,
		.vendor_id		= 0x7F, /* AMIC_ID left byte */
		.vendor_id_ext		= 0x37, /* AMIC_ID right byte */
		.model_id_left_byte	= 0x20, /* AMIC_A25L40PU left byte */
		.model_id_right_byte	= 0x13, /* AMIC_A25L40PU right byte */
	};
	MOCK_LINUX_SPI(&probe_io_state);

	const char *expected_matched_names[2] = {"A25L40PT", "A25L40PU"};
	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				NULL, /* no fixed name, go through all flashchips */
				expected_matched_names, 2);

	print_probing_results(probe_io_state);

	assert_int_equal(PROBE_COUNT_JEDEC_RDID_4, probe_io_state.opcode_counter);
	// FIXME: change to assert_int_equal after caching is fully implemented.
	// At the moment the number of opcode calls are greater than, because not all
	// probing functions are using cache.
	assert_true((probe_io_state.counter >= PROBE_COUNT_ALL_SPI_OPCODES)
		       && (probe_io_state.counter <= flashchips_size));
	assert_int_equal(PROBE_COUNT_JEDEC_SFDP_SELECT, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_jedec_rdid4_no_matches_found(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= JEDEC_RDID,
		.readcount		= 4, /* 4 bytes for RDID4 */
		.writecount		= JEDEC_RDID_OUTSIZE,
		/* The values below represent non-existent model, we expect no matches found. */
		.vendor_id		= 0x00,
		.vendor_id_ext		= 0x00,
		.model_id_left_byte	= 0xFF,
		.model_id_right_byte	= 0xFF,
	};
	MOCK_LINUX_SPI(&probe_io_state);

	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				NULL, /* no fixed name, go through all flashchips */
				NULL /* no matched names expected */, 0);

	print_probing_results(probe_io_state);

	/* No matches, but we needed to go through everything to discover that. */
	assert_int_equal(PROBE_COUNT_JEDEC_RDID_4, probe_io_state.opcode_counter);
	// FIXME: change to assert_int_equal after caching is fully implemented.
	// At the moment the number of opcode calls are greater than, because not all
	// probing functions are using cache.
	assert_true((probe_io_state.counter >= PROBE_COUNT_ALL_SPI_OPCODES)
			&& (probe_io_state.counter <= flashchips_size));
	assert_int_equal(PROBE_COUNT_JEDEC_SFDP, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_big_spansion_fixed_chipname(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= JEDEC_RDID,
		.readcount		= 6,
		.writecount		= JEDEC_RDID_OUTSIZE,
		.vendor_id		= 0x01, /* SPANSION_ID */
		.model_id_left_byte	= 0x02, /* SPANSION_S25FS512S_UL 1st byte */
		.model_id_right_byte	= 0x20, /* SPANSION_S25FS512S_UL 2nd byte */
		.model_id_ext_byte1	= 0x00, /* SPANSION_S25FS512S_UL 3rd byte */
		.model_id_ext_byte2	= 0x81, /* SPANSION_S25FS512S_UL 4th byte */
	};
	MOCK_LINUX_SPI(&probe_io_state);

	const char *expected_matched_names[1] = {"S25FS512S"};
	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				"S25FS512S", expected_matched_names, 1);

	print_probing_results(probe_io_state);

	/* Since fixed chip name was given, probing should happen only once, for that name. */
	assert_int_equal(1, probe_io_state.opcode_counter);
	assert_int_equal(1, probe_io_state.counter);
	assert_int_equal(0, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_big_spansion_try_all_flashchips(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= JEDEC_RDID,
		.readcount		= 6,
		.writecount		= JEDEC_RDID_OUTSIZE,
		.vendor_id		= 0x01, /* SPANSION_ID */
		.model_id_left_byte	= 0x02, /* SPANSION_S25FS512S_UL 1st byte */
		.model_id_right_byte	= 0x20, /* SPANSION_S25FS512S_UL 2nd byte */
		.model_id_ext_byte1	= 0x00, /* SPANSION_S25FS512S_UL 3rd byte */
		.model_id_ext_byte2	= 0x81, /* SPANSION_S25FS512S_UL 4th byte */
	};
	MOCK_LINUX_SPI(&probe_io_state);

	const char *expected_matched_names[1] = {"S25FS512S"};
	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				NULL, /* no fixed name, go through all flashchips */
				expected_matched_names, 1);

	print_probing_results(probe_io_state);

	// FIXME: change to assert_int_equal after caching is fully implemented.
	// At the moment the number of opcode calls are greater than, because not all
	// probing functions are using cache.
	assert_true((probe_io_state.opcode_counter >= PROBE_COUNT_JEDEC_RDID_6)
			&& (probe_io_state.opcode_counter <= flashchips_size));
	assert_true((probe_io_state.counter >= PROBE_COUNT_ALL_SPI_OPCODES)
		       && (probe_io_state.counter <= flashchips_size));
	assert_int_equal(PROBE_COUNT_JEDEC_SFDP, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_big_spansion_no_matches_found(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= JEDEC_RDID,
		.readcount		= 6,
		.writecount		= JEDEC_RDID_OUTSIZE,
		/* The values below represent non-existent model, we expect no matches found. */
		.vendor_id		= 0x00,
		.vendor_id_ext		= 0x00,
		.model_id_left_byte	= 0xFF,
		.model_id_right_byte	= 0xFF,
		.model_id_ext_byte1	= 0xFF,
		.model_id_ext_byte2	= 0xFF,
	};
	MOCK_LINUX_SPI(&probe_io_state);

	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				NULL, /* no fixed name, go through all flashchips */
				NULL /* no matched names expected */, 0);

	print_probing_results(probe_io_state);

	/* No matches, but we needed to go through everything to discover that. */
	// FIXME: change to assert_int_equal after caching is fully implemented.
	// At the moment the number of opcode calls are greater than, because not all
	// probing functions are using cache.
	assert_true((probe_io_state.opcode_counter >= PROBE_COUNT_JEDEC_RDID_6)
			&& (probe_io_state.opcode_counter <= flashchips_size));
	assert_true((probe_io_state.counter >= PROBE_COUNT_ALL_SPI_OPCODES)
		       && (probe_io_state.counter <= flashchips_size));
	assert_int_equal(PROBE_COUNT_JEDEC_SFDP, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_st95_fixed_chipname(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= ST_M95_RDID,
		.readcount		= ST_M95_RDID_INSIZE,
		.writecount		= ST_M95_RDID_3BA_OUTSIZE,
		.vendor_id		= 0x20, /* ST_ID */
		.model_id_left_byte	= 0x00, /* ST_M95M02 1st byte */
		.model_id_right_byte	= 0x12, /* ST_M95M02 2nd byte */
	};
	MOCK_LINUX_SPI(&probe_io_state);

	const char *expected_matched_names[1] = {"M95M02"};
	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				"M95M02", expected_matched_names, 1);

	print_probing_results(probe_io_state);

	/* Since fixed chip name was given, probing should happen only once, for that name. */
	assert_int_equal(1, probe_io_state.opcode_counter);
	assert_int_equal(1, probe_io_state.counter);
	assert_int_equal(0, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_st95_try_all_flashchips(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= ST_M95_RDID,
		.readcount		= ST_M95_RDID_INSIZE,
		.writecount		= ST_M95_RDID_3BA_OUTSIZE,
		.vendor_id		= 0x20, /* ST_ID */
		.model_id_left_byte	= 0x00, /* ST_M95M02 1st byte */
		.model_id_right_byte	= 0x12, /* ST_M95M02 2nd byte */
	};
	MOCK_LINUX_SPI(&probe_io_state);

	const char *expected_matched_names[1] = {"M95M02"};
	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				NULL, /* no fixed name, go through all flashchips */
				expected_matched_names, 1);

	print_probing_results(probe_io_state);

	// FIXME: change to assert_int_equal after caching is fully implemented.
	// At the moment the number of opcode calls are greater than, because not all
	// probing functions are using cache.
	assert_true((probe_io_state.opcode_counter >= PROBE_COUNT_JEDEC_ST_M95_RDID)
			&& (probe_io_state.opcode_counter <= flashchips_size));
	assert_true((probe_io_state.counter >= PROBE_COUNT_ALL_SPI_OPCODES)
		       && (probe_io_state.counter <= flashchips_size));
	assert_int_equal(PROBE_COUNT_JEDEC_SFDP, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_st95_no_matches_found(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= ST_M95_RDID,
		.readcount		= ST_M95_RDID_INSIZE,
		.writecount		= ST_M95_RDID_3BA_OUTSIZE,
		/* The values below represent non-existent model, we expect no matches found. */
		.vendor_id		= 0x00,
		.model_id_left_byte	= 0xFF,
		.model_id_right_byte	= 0xFF,
	};
	MOCK_LINUX_SPI(&probe_io_state);

	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				NULL, /* no fixed name, go through all flashchips */
				NULL /* no matched names expected */, 0);

	print_probing_results(probe_io_state);

	/* No matches, but we needed to go through everything to discover that. */
	// FIXME: change to assert_int_equal after caching is fully implemented.
	// At the moment the number of opcode calls are greater than, because not all
	// probing functions are using cache.
	assert_true((probe_io_state.opcode_counter >= PROBE_COUNT_JEDEC_ST_M95_RDID)
			&& (probe_io_state.opcode_counter <= flashchips_size));
	assert_true((probe_io_state.counter >= PROBE_COUNT_ALL_SPI_OPCODES)
		       && (probe_io_state.counter <= flashchips_size));
	assert_int_equal(PROBE_COUNT_JEDEC_SFDP, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_at25f_rdid_fixed_chipname(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= AT25F_RDID,
		.readcount		= AT25F_RDID_INSIZE,
		.writecount		= AT25F_RDID_OUTSIZE,
		.vendor_id		= 0x1F, /* Atmel */
		.model_id_left_byte	= 0x63, /* ATMEL_AT25F2048 */
		.model_id_right_byte	= 0x00, /* Not used for ATMEL_AT25F2048 */
	};
	MOCK_LINUX_SPI(&probe_io_state);

	const char *expected_matched_names[1] = {"AT25F2048"};
	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				"AT25F2048", expected_matched_names, 1);

	print_probing_results(probe_io_state);

	/* Since fixed chip name was given, probing should happen only once, for that name. */
	assert_int_equal(1, probe_io_state.opcode_counter);
	assert_int_equal(1, probe_io_state.counter);
	assert_int_equal(0, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_at25f_rdid_try_all_flashchips(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= AT25F_RDID,
		.readcount		= AT25F_RDID_INSIZE,
		.writecount		= AT25F_RDID_OUTSIZE,
		.vendor_id		= 0x1F, /* Atmel */
		.model_id_left_byte	= 0x63, /* ATMEL_AT25F2048 */
		.model_id_right_byte	= 0x00, /* Not used for ATMEL_AT25F2048 */
	};
	MOCK_LINUX_SPI(&probe_io_state);

	const char *expected_matched_names[1] = {"AT25F2048"};
	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				NULL, /* no fixed name, go through all flashchips */
				expected_matched_names, 1);

	print_probing_results(probe_io_state);

	assert_int_equal(PROBE_COUNT_AT25F_RDID, probe_io_state.opcode_counter);

	// Uncomment when caching is fixed for all opcodes
	// assert_int_equal(PROBE_COUNT_ALL_SPI_OPCODES, probe_io_state.counter);
	assert_int_equal(PROBE_COUNT_JEDEC_SFDP, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_at25f_rdid_no_matches_found(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= AT25F_RDID,
		.readcount		= AT25F_RDID_INSIZE,
		.writecount		= AT25F_RDID_OUTSIZE,
		/* The values below represent non-existent chip. */
		.vendor_id		= 0x00,
		.model_id_left_byte	= 0xff,
		.model_id_right_byte	= 0xff,
	};
	MOCK_LINUX_SPI(&probe_io_state);

	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				NULL, /* no fixed name, go through all flashchips */
				NULL, 0);

	print_probing_results(probe_io_state);

	/* No matches, but we need to go through everything to find that out. */
	assert_int_equal(PROBE_COUNT_AT25F_RDID, probe_io_state.opcode_counter);

	// Uncomment when caching is fixed for all opcodes
	// assert_int_equal(PROBE_COUNT_ALL_SPI_OPCODES, probe_io_state.counter);
	assert_int_equal(PROBE_COUNT_JEDEC_SFDP, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_jedec_rems_fixed_chipname(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= JEDEC_REMS,
		.readcount		= JEDEC_REMS_INSIZE,
		.writecount		= JEDEC_REMS_OUTSIZE,
		.vendor_id		= 0xBF, /* SST_ID */
		.model_id_left_byte	= 0x49, /* SST_SST25VF010_REMS */
		.model_id_right_byte	= 0xff, /* Not used for SST_SST25VF010_REMS */
	};
	MOCK_LINUX_SPI(&probe_io_state);

	const char *expected_matched_names[1] = {"SST25VF010(A)"};
	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				"SST25VF010(A)", expected_matched_names, 1);

	print_probing_results(probe_io_state);

	/* Since fixed chip name was given, probing should happen only once, for that name. */
	assert_int_equal(1, probe_io_state.opcode_counter);
	assert_int_equal(1, probe_io_state.counter);
	assert_int_equal(0, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_jedec_rems_try_all_flashchips(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= JEDEC_REMS,
		.readcount		= JEDEC_REMS_INSIZE,
		.writecount		= JEDEC_REMS_OUTSIZE,
		.vendor_id		= 0xBF, /* SST_ID */
		.model_id_left_byte	= 0x49, /* SST_SST25VF010_REMS */
		.model_id_right_byte	= 0xff, /* Not used for SST_SST25VF010_REMS */
	};
	MOCK_LINUX_SPI(&probe_io_state);

	const char *expected_matched_names[1] = {"SST25VF010(A)"};
	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				NULL, /* no fixed name, go through all flashchips */
				expected_matched_names, 1);

	print_probing_results(probe_io_state);

	// FIXME: change to assert_int_equal after caching is fully implemented.
	// At the moment the number of opcode calls are greater than, because not all
	// probing functions are using cache.
	assert_true((probe_io_state.opcode_counter >= PROBE_COUNT_JEDEC_REMS)
			&& (probe_io_state.opcode_counter <= flashchips_size));
	assert_true((probe_io_state.counter >= PROBE_COUNT_ALL_SPI_OPCODES)
		       && (probe_io_state.counter <= flashchips_size));
	assert_int_equal(PROBE_COUNT_JEDEC_SFDP, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}

void probe_jedec_rems_no_matches_found(void **state)
{
	struct probe_io_state probe_io_state = {
		.opcode			= JEDEC_REMS,
		.readcount		= JEDEC_REMS_INSIZE,
		.writecount		= JEDEC_REMS_OUTSIZE,
		/* The values below represent non-existent model, we expect no matches found. */
		.vendor_id		= 0x00,
		.model_id_left_byte	= 0xFF,
	};
	MOCK_LINUX_SPI(&probe_io_state);

	run_probe_v2_lifecycle(state, &linux_spi_io, &programmer_linux_spi, "dev=/dev/null",
				NULL, /* no fixed name, go through all flashchips */
				NULL, 0);

	print_probing_results(probe_io_state);

	/* No matches, but we need to go through everything to find that out. */
	// FIXME: change to assert_int_equal after caching is fully implemented.
	// At the moment the number of opcode calls are greater than, because not all
	// probing functions are using cache.
	assert_true((probe_io_state.opcode_counter >= PROBE_COUNT_JEDEC_REMS)
			&& (probe_io_state.opcode_counter <= flashchips_size));
	assert_true((probe_io_state.counter >= PROBE_COUNT_ALL_SPI_OPCODES)
		       && (probe_io_state.counter <= flashchips_size));
	assert_int_equal(PROBE_COUNT_JEDEC_SFDP, probe_io_state.sfdp_counter);
	assert_int_equal(0, probe_io_state.non_spi25_cmd_counter);
}
#else
	SKIP_TEST(probe_jedec_rdid3_fixed_chipname)
	SKIP_TEST(probe_jedec_rdid3_try_all_flashchips)
	SKIP_TEST(probe_jedec_rdid3_no_matches_found)
	SKIP_TEST(probe_jedec_res1_fixed_chipname)
	SKIP_TEST(probe_jedec_res1_try_all_flashchips)
	SKIP_TEST(probe_jedec_res1_no_matches_found)
	SKIP_TEST(probe_jedec_res2_fixed_chipname)
	SKIP_TEST(probe_jedec_res2_try_all_flashchips)
	SKIP_TEST(probe_jedec_res2_no_matches_found)
	SKIP_TEST(probe_jedec_rdid4_fixed_chipname)
	SKIP_TEST(probe_jedec_rdid4_try_all_flashchips)
	SKIP_TEST(probe_jedec_rdid4_no_matches_found)
	SKIP_TEST(probe_big_spansion_fixed_chipname)
	SKIP_TEST(probe_big_spansion_try_all_flashchips)
	SKIP_TEST(probe_big_spansion_no_matches_found)
	SKIP_TEST(probe_st95_fixed_chipname)
	SKIP_TEST(probe_st95_try_all_flashchips)
	SKIP_TEST(probe_st95_no_matches_found)
	SKIP_TEST(probe_at25f_rdid_fixed_chipname)
	SKIP_TEST(probe_at25f_rdid_try_all_flashchips)
	SKIP_TEST(probe_at25f_rdid_no_matches_found)
	SKIP_TEST(probe_jedec_rems_fixed_chipname)
	SKIP_TEST(probe_jedec_rems_try_all_flashchips)
	SKIP_TEST(probe_jedec_rems_no_matches_found)
#endif /* CONFIG_LINUX_SPI */
