/*
 * SPDX-License-Identifier: GPL-2.0-or-later
 * SPDX-FileCopyrightText: 2026 Abdelkader Boudih <coreboot@seuros.com>
 */

	{
		/* Dosilicon FM25M64C datasheet Rev.10 */
		.vendor		= "Fidelix",
		.name		= "FM25M64C",
		.bustype	= BUS_SPI,
		.manufacture_id	= FIDELIX_ID,
		.model_id	= FIDELIX_FM25M64C,
		.total_size	= SIZE_8MiB,
		.page_size	= 256,
		/* supports SFDP */
		/* OTP: 512B secured OTP; enter 0xB1, exit 0xC1, lock-down via security register 0x2F */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP | FEATURE_QPI | FEATURE_SCUR |
				  FEATURE_WRSR_EXT2 | FEATURE_WRSR2,
		.tested		= TEST_OK_PREW,
		.probe		= PROBE_SPI_RDID,
		.probe_timing	= TIMING_ZERO,
		.block_erasers	= SPI_ERASERS_20_52_D8_60_C7(SIZE_8MiB),
		.printlock	= SPI_PRETTYPRINT_STATUS_REGISTER_SRWD_SEC_TB_BP2_WELWIP,
		.unlock		= SPI_DISABLE_BLOCKPROTECT,
		.write		= SPI_CHIP_WRITE256,
		.read		= SPI_CHIP_READ,
		.voltage	= {MV_1650, MV_1950},
		.reg_bits	=
		{
			.srp    = {STATUS1, 7, RW},
			.srl    = {STATUS2, 0, RW},
			.bp     = {{STATUS1, 2, RW}, {STATUS1, 3, RW}, {STATUS1, 4, RW}},
			.tb     = {STATUS1, 5, RW},
			.sec    = {STATUS1, 6, RW},
			.cmp    = {STATUS2, 6, RW},
		},
		.decode_range	= DECODE_RANGE_SPI25,
	},

	{
		/* Dosilicon FM25M4AA datasheet Rev.11 */
		.vendor		= "Fidelix",
		.name		= "FM25M4AA",
		.bustype	= BUS_SPI,
		.manufacture_id	= FIDELIX_ID,
		.model_id	= FIDELIX_FM25M4AA,
		.total_size	= SIZE_16MiB,
		.page_size	= 256,
		/* supports SFDP */
		/* OTP: 512B secured OTP; enter 0xB1, exit 0xC1, lock-down via security register 0x2F */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP | FEATURE_QPI | FEATURE_SCUR |
				  FEATURE_WRSR_EXT2 | FEATURE_WRSR2,
		.tested		= TEST_OK_PREW,
		.probe		= PROBE_SPI_RDID,
		.probe_timing	= TIMING_ZERO,
		.block_erasers	= SPI_ERASERS_20_52_D8_60_C7(SIZE_16MiB),
		.printlock	= SPI_PRETTYPRINT_STATUS_REGISTER_SRWD_SEC_TB_BP2_WELWIP,
		.unlock		= SPI_DISABLE_BLOCKPROTECT,
		.write		= SPI_CHIP_WRITE256,
		.read		= SPI_CHIP_READ,
		.voltage	= {MV_1650, MV_1950},
		.reg_bits	=
		{
			.srp    = {STATUS1, 7, RW},
			.srl    = {STATUS2, 0, RW},
			.bp     = {{STATUS1, 2, RW}, {STATUS1, 3, RW}, {STATUS1, 4, RW}},
			.tb     = {STATUS1, 5, RW},
			.sec    = {STATUS1, 6, RW},
			.cmp    = {STATUS2, 6, RW},
		},
		.decode_range	= DECODE_RANGE_SPI25,
	},

	{
		/* Fidelix FM25Q08 datasheet preliminary Aug.18.2010 */
		.vendor		= "Fidelix",
		.name		= "FM25Q08",
		.bustype	= BUS_SPI,
		.manufacture_id	= FIDELIX_ID,
		.model_id	= FIDELIX_FM25Q08,
		.total_size	= SIZE_1MiB,
		.page_size	= 256,
		/* OTP: 512B secured OTP; enter 0xB1, exit 0xC1, lock-down via security register 0x2F */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP | FEATURE_SCUR | FEATURE_WRSR_EXT2,
		.tested		= TEST_OK_PREW,
		.probe		= PROBE_SPI_RDID,
		.probe_timing	= TIMING_ZERO,
		.block_erasers	= SPI_ERASERS_20_52_D8_60_C7(SIZE_1MiB),
		.printlock	= SPI_PRETTYPRINT_STATUS_REGISTER_SRWD_SEC_TB_BP2_WELWIP,
		.unlock		= SPI_DISABLE_BLOCKPROTECT,
		.write		= SPI_CHIP_WRITE256,
		.read		= SPI_CHIP_READ,
		.voltage	= {MV_2700, MV_3600},
		.reg_bits	=
		{
			.srp    = {STATUS1, 7, RW},
			.srl    = {STATUS2, 0, RW},
			.bp     = {{STATUS1, 2, RW}, {STATUS1, 3, RW}, {STATUS1, 4, RW}},
			.tb     = {STATUS1, 5, RW},
			.sec    = {STATUS1, 6, RW},
		},
		.decode_range	= DECODE_RANGE_SPI25,
	},

	{
		/* Fidelix FM25Q32 datasheet Rev.06 */
		.vendor		= "Fidelix",
		.name		= "FM25Q32",
		.bustype	= BUS_SPI,
		.manufacture_id	= FIDELIX_ID,
		.model_id	= FIDELIX_FM25Q32,
		.total_size	= SIZE_4MiB,
		.page_size	= 256,
		/* supports SFDP */
		/* OTP: 512B secured OTP; enter 0xB1, exit 0xC1, lock-down via security register 0x2F */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP | FEATURE_SCUR | FEATURE_WRSR_EXT2,
		.tested		= TEST_OK_PREW,
		.probe		= PROBE_SPI_RDID,
		.probe_timing	= TIMING_ZERO,
		.block_erasers	= SPI_ERASERS_20_52_D8_60_C7(SIZE_4MiB),
		.printlock	= SPI_PRETTYPRINT_STATUS_REGISTER_SRWD_SEC_TB_BP2_WELWIP,
		.unlock		= SPI_DISABLE_BLOCKPROTECT,
		.write		= SPI_CHIP_WRITE256,
		.read		= SPI_CHIP_READ,
		.voltage	= {MV_2700, MV_3600},
		.reg_bits	=
		{
			.srp    = {STATUS1, 7, RW},
			.srl    = {STATUS2, 0, RW},
			.bp     = {{STATUS1, 2, RW}, {STATUS1, 3, RW}, {STATUS1, 4, RW}},
			.tb     = {STATUS1, 5, RW},
			.sec    = {STATUS1, 6, RW},
		},
		.decode_range	= DECODE_RANGE_SPI25,
	},

	{
		/* Dosilicon FM25Q64A datasheet Rev.03 */
		.vendor		= "Fidelix",
		.name		= "FM25Q64A",
		.bustype	= BUS_SPI,
		.manufacture_id	= FIDELIX_ID,
		.model_id	= FIDELIX_FM25Q64,
		.total_size	= SIZE_8MiB,
		.page_size	= 256,
		/* supports SFDP */
		/* OTP: 512B secured OTP; enter 0xB1, exit 0xC1, lock-down via security register 0x2F */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP | FEATURE_QPI | FEATURE_SCUR |
				  FEATURE_WRSR_EXT2 | FEATURE_WRSR2,
		.tested		= TEST_OK_PREW,
		.probe		= PROBE_SPI_RDID,
		.probe_timing	= TIMING_ZERO,
		.block_erasers	= SPI_ERASERS_20_52_D8_60_C7(SIZE_8MiB),
		.printlock	= SPI_PRETTYPRINT_STATUS_REGISTER_SRWD_SEC_TB_BP2_WELWIP,
		.unlock		= SPI_DISABLE_BLOCKPROTECT,
		.write		= SPI_CHIP_WRITE256,
		.read		= SPI_CHIP_READ,
		.voltage	= {MV_2700, MV_3600},
		.reg_bits	=
		{
			.srp    = {STATUS1, 7, RW},
			.srl    = {STATUS2, 0, RW},
			.bp     = {{STATUS1, 2, RW}, {STATUS1, 3, RW}, {STATUS1, 4, RW}},
			.tb     = {STATUS1, 5, RW},
			.sec    = {STATUS1, 6, RW},
			.cmp    = {STATUS2, 6, RW},
		},
		.decode_range	= DECODE_RANGE_SPI25,
	},
