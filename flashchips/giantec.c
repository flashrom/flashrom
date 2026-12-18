/*
 * SPDX-License-Identifier: GPL-2.0-or-later
 * SPDX-FileCopyrightText: 2026 Abdelkader Boudih <coreboot@seuros.com>
 */

	{
		.vendor		= "Giantec",
		.name		= "GT25D20E/GT25Q20F/GT25Q20FL",
		.bustype	= BUS_SPI,
		.manufacture_id	= GIANTEC_ID,
		.model_id	= GIANTEC_GT25Q20,
		.total_size	= SIZE_256KiB,
		.page_size	= 256,
		/* GT25D20E datasheet V2.1, GT25Q20F V1.2, GT25Q20FL V1.1 */
		/* GT25D20E has a single status register with DRV bits in place of SEC/TB, so WP is not modeled */
		.feature_bits	= FEATURE_WRSR_WREN,
		.tested		= TEST_OK_PREW,
		.probe		= PROBE_SPI_RDID,
		.probe_timing	= TIMING_ZERO,
		.block_erasers	= SPI_ERASERS_20_52_D8_60_C7(SIZE_256KiB),
		.printlock	= SPI_PRETTYPRINT_STATUS_REGISTER_BP2_SRWD,
		.unlock		= SPI_DISABLE_BLOCKPROTECT_BP2_SRWD,
		.write		= SPI_CHIP_WRITE256,
		.read		= SPI_CHIP_READ,
		.voltage	= {MV_1650, MV_3600},
	},

	{
		.vendor		= "Giantec",
		.name		= "GT25Q40C/GT25Q40D",
		.bustype	= BUS_SPI,
		.manufacture_id	= GIANTEC_ID,
		.model_id	= GIANTEC_GT25Q40,
		.total_size	= SIZE_512KiB,
		.page_size	= 256,
		/* GT25Q40C datasheet V3.6, GT25Q40D V2.2 */
		/* supports SFDP */
		/* OTP: 4 x 256B security registers; read 0x48; write 0x42, erase 0x44 */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP |
				  FEATURE_WRSR_EXT2 | FEATURE_WRSR2 | FEATURE_WRSR3,
		.tested		= TEST_OK_PREW,
		.probe		= PROBE_SPI_RDID,
		.probe_timing	= TIMING_ZERO,
		.block_erasers	= SPI_ERASERS_20_52_D8_60_C7(SIZE_512KiB),
		.printlock	= SPI_PRETTYPRINT_STATUS_REGISTER_SRWD_SEC_TB_BP2_WELWIP,
		.unlock		= SPI_DISABLE_BLOCKPROTECT,
		.write		= SPI_CHIP_WRITE256,
		.read		= SPI_CHIP_READ,
		.voltage	= {MV_1650, MV_3600},
		.reg_bits	=
		{
			.srp	= {STATUS1, 7, RW},
			.srl	= {STATUS2, 0, RW},
			.bp	= {{STATUS1, 2, RW}, {STATUS1, 3, RW}, {STATUS1, 4, RW}},
			.tb	= {STATUS1, 5, RW},
			.sec	= {STATUS1, 6, RW},
			.cmp	= {STATUS2, 6, RW},
		},
		.decode_range	= DECODE_RANGE_SPI25,
	},

	{
		.vendor		= "Giantec",
		.name		= "GT25Q80A/GT25Q80A-L/GT25Q80C",
		.bustype	= BUS_SPI,
		.manufacture_id	= GIANTEC_ID,
		.model_id	= GIANTEC_GT25Q80,
		.total_size	= SIZE_1MiB,
		.page_size	= 256,
		/* GT25Q80A datasheet V2.1, GT25Q80A-L V2.0, GT25Q80C V1.3 */
		/* supports SFDP */
		/* OTP: 4 x 256B (A, A-L) or 3 x 1024B (C) security registers; read 0x48; write 0x42, erase 0x44 */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP |
				  FEATURE_WRSR_EXT2 | FEATURE_WRSR2 | FEATURE_WRSR3,
		.tested		= TEST_OK_PREW,
		.probe		= PROBE_SPI_RDID,
		.probe_timing	= TIMING_ZERO,
		.block_erasers	= SPI_ERASERS_20_52_D8_60_C7(SIZE_1MiB),
		.printlock	= SPI_PRETTYPRINT_STATUS_REGISTER_SRWD_SEC_TB_BP2_WELWIP,
		.unlock		= SPI_DISABLE_BLOCKPROTECT,
		.write		= SPI_CHIP_WRITE256,
		.read		= SPI_CHIP_READ,
		/* GT25Q80A-L limits the common range to 1.65-2.1V, rounded down to MV_2000 */
		.voltage	= {MV_1650, MV_2000},
		.reg_bits	=
		{
			.srp	= {STATUS1, 7, RW},
			.srl	= {STATUS2, 0, RW},
			.bp	= {{STATUS1, 2, RW}, {STATUS1, 3, RW}, {STATUS1, 4, RW}},
			.tb	= {STATUS1, 5, RW},
			.sec	= {STATUS1, 6, RW},
			.cmp	= {STATUS2, 6, RW},
		},
		.decode_range	= DECODE_RANGE_SPI25,
	},

	{
		.vendor		= "Giantec",
		.name		= "GT25Q16A/GT25Q16A-L/GT25Q16BL",
		.bustype	= BUS_SPI,
		.manufacture_id	= GIANTEC_ID,
		.model_id	= GIANTEC_GT25Q16,
		.total_size	= SIZE_2MiB,
		.page_size	= 256,
		/* GT25Q16A datasheet V2.2, GT25Q16A-L V1.8, GT25Q16BL V1.1 */
		/* supports SFDP */
		/* OTP: 4 x 256B security registers; read 0x48; write 0x42, erase 0x44 */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP |
				  FEATURE_WRSR_EXT2 | FEATURE_WRSR2 | FEATURE_WRSR3,
		.tested		= TEST_OK_PREW,
		.probe		= PROBE_SPI_RDID,
		.probe_timing	= TIMING_ZERO,
		.block_erasers	= SPI_ERASERS_20_52_D8_60_C7(SIZE_2MiB),
		.printlock	= SPI_PRETTYPRINT_STATUS_REGISTER_SRWD_SEC_TB_BP2_WELWIP,
		.unlock		= SPI_DISABLE_BLOCKPROTECT,
		.write		= SPI_CHIP_WRITE256,
		.read		= SPI_CHIP_READ,
		/* GT25Q16A-L limits the common range to 1.65-1.95V */
		.voltage	= {MV_1650, MV_1950},
		.reg_bits	=
		{
			.srp	= {STATUS1, 7, RW},
			.srl	= {STATUS2, 0, RW},
			.bp	= {{STATUS1, 2, RW}, {STATUS1, 3, RW}, {STATUS1, 4, RW}},
			.tb	= {STATUS1, 5, RW},
			.sec	= {STATUS1, 6, RW},
			.cmp	= {STATUS2, 6, RW},
		},
		.decode_range	= DECODE_RANGE_SPI25,
	},

	{
		.vendor		= "Giantec",
		.name		= "GT25Q32A/GT25Q32B",
		.bustype	= BUS_SPI,
		.manufacture_id	= GIANTEC_ID,
		.model_id	= GIANTEC_GT25Q32,
		.total_size	= SIZE_4MiB,
		.page_size	= 256,
		/* GT25Q32A datasheet V2.5, GT25Q32B V2.1 */
		/* supports SFDP */
		/* OTP: 3 x 1024B security registers; read 0x48; write 0x42, erase 0x44 */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP |
				  FEATURE_WRSR_EXT2 | FEATURE_WRSR2 | FEATURE_WRSR3,
		.tested		= TEST_OK_PREW,
		.probe		= PROBE_SPI_RDID,
		.probe_timing	= TIMING_ZERO,
		.block_erasers	= SPI_ERASERS_20_52_D8_60_C7(SIZE_4MiB),
		.printlock	= SPI_PRETTYPRINT_STATUS_REGISTER_SRWD_SEC_TB_BP2_WELWIP,
		.unlock		= SPI_DISABLE_BLOCKPROTECT,
		.write		= SPI_CHIP_WRITE256,
		.read		= SPI_CHIP_READ,
		/* GT25Q32B limits the common range to 1.65-2.1V, rounded down to MV_2000 */
		.voltage	= {MV_1650, MV_2000},
		.reg_bits	=
		{
			.srp	= {STATUS1, 7, RW},
			.srl	= {STATUS2, 0, RW},
			.bp	= {{STATUS1, 2, RW}, {STATUS1, 3, RW}, {STATUS1, 4, RW}},
			.tb	= {STATUS1, 5, RW},
			.sec	= {STATUS1, 6, RW},
			.cmp	= {STATUS2, 6, RW},
			.wps	= {STATUS3, 2, RW},
		},
		.decode_range	= DECODE_RANGE_SPI25,
	},

	{
		.vendor		= "Giantec",
		.name		= "GT25Q64A",
		.bustype	= BUS_SPI,
		.manufacture_id	= GIANTEC_ID,
		.model_id	= GIANTEC_GT25Q64,
		.total_size	= SIZE_8MiB,
		.page_size	= 256,
		/* GT25Q64A-S datasheet V1.9 */
		/* supports SFDP */
		/* OTP: 3 x 2048B security registers; read 0x48; write 0x42, erase 0x44 */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP | FEATURE_QPI |
				  FEATURE_WRSR_EXT2 | FEATURE_WRSR2 | FEATURE_WRSR3,
		.tested		= TEST_OK_PREW,
		.probe		= PROBE_SPI_RDID,
		.probe_timing	= TIMING_ZERO,
		.block_erasers	= SPI_ERASERS_20_52_D8_60_C7(SIZE_8MiB),
		.printlock	= SPI_PRETTYPRINT_STATUS_REGISTER_SRWD_SEC_TB_BP2_WELWIP,
		.unlock		= SPI_DISABLE_BLOCKPROTECT,
		.write		= SPI_CHIP_WRITE256,
		.read		= SPI_CHIP_READ,
		.voltage	= {MV_2300, MV_3600},
		.reg_bits	=
		{
			.srp	= {STATUS1, 7, RW},
			.srl	= {STATUS2, 0, RW},
			.bp	= {{STATUS1, 2, RW}, {STATUS1, 3, RW}, {STATUS1, 4, RW}},
			.tb	= {STATUS1, 5, RW},
			.sec	= {STATUS1, 6, RW},
			.cmp	= {STATUS2, 6, RW},
			.wps	= {STATUS3, 2, RW},
		},
		.decode_range	= DECODE_RANGE_SPI25,
	},
