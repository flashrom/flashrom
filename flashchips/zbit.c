/*
 * SPDX-License-Identifier: GPL-2.0-or-later
 * SPDX-FileCopyrightText: 2026 Stump Creek Technical Services LLC <mstoops@stumpcreektechnicalservices.com>
 */

	{
		.vendor		= "Zbit Semiconductor, Inc.",
		.name		= "Z25WQ20A",
		.bustype	= BUS_SPI,
		.manufacture_id	= ZBIT_ID_NOPREFIX,
		.model_id	= ZBIT_Z25WQ20A,
		.total_size	= SIZE_256KiB,
		.page_size	= 256,
		/* supports SFDP */
		/* OTP: 3 x 256B security registers; read 0x48; write 0x42, erase 0x44 */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP |
				  FEATURE_WRSR_EXT2 | FEATURE_WRSR2 | FEATURE_WRSR3,
		.tested		= TEST_OK_PREW,
		.probe		= PROBE_SPI_RDID,
		.probe_timing	= TIMING_ZERO,
		.block_erasers	= SPI_ERASERS_20_52_D8_60_C7(SIZE_256KiB),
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
		.vendor		= "Zbit Semiconductor, Inc.",
		.name		= "Z25WQ40A/ZB25WQ40A",
		.bustype	= BUS_SPI,
		.manufacture_id	= ZBIT_ID_NOPREFIX,
		.model_id	= ZBIT_Z25WQ40A,
		.total_size	= SIZE_512KiB,
		.page_size	= 256,
		/* supports SFDP */
		/* OTP: 2 x 512B (Z25WQ40A) or 3 x 512B (ZB25WQ40A) security registers; read 0x48; write 0x42, erase 0x44 */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP |
				  FEATURE_WRSR_EXT2 | FEATURE_WRSR2,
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
		.vendor		= "Zbit Semiconductor, Inc.",
		.name		= "ZB25D40C",
		.bustype	= BUS_SPI,
		.manufacture_id	= ZBIT_ID_NOPREFIX,
		.model_id	= ZBIT_ZB25D40C,
		.total_size	= SIZE_512KiB,
		.page_size	= 256,
		/* supports SFDP */
		/* OTP: 3 x 512B security registers; read 0x48; write 0x42, erase 0x44 */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP |
				  FEATURE_WRSR_EXT2 | FEATURE_WRSR2,
		.tested		= TEST_OK_PREW,
		.probe		= PROBE_SPI_RDID,
		.probe_timing	= TIMING_ZERO,
		.block_erasers	= SPI_ERASERS_20_52_D8_60_C7(SIZE_512KiB),
		.printlock	= SPI_PRETTYPRINT_STATUS_REGISTER_SRWD_SEC_TB_BP2_WELWIP,
		.unlock		= SPI_DISABLE_BLOCKPROTECT,
		.write		= SPI_CHIP_WRITE256,
		.read		= SPI_CHIP_READ,
		.voltage	= {MV_2700, MV_3600},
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
		.vendor		= "Zbit Semiconductor, Inc.",
		.name		= "ZB25WD40C",
		.bustype	= BUS_SPI,
		.manufacture_id	= ZBIT_ID_NOPREFIX,
		.model_id	= ZBIT_ZB25WD40C,
		.total_size	= SIZE_512KiB,
		.page_size	= 256,
		/* supports SFDP */
		/* OTP: 3 x 512B security registers; read 0x48; write 0x42, erase 0x44 */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP |
				  FEATURE_WRSR_EXT2 | FEATURE_WRSR2,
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
		.vendor		= "Zbit Semiconductor, Inc.",
		.name		= "ZB25D80C",
		.bustype	= BUS_SPI,
		.manufacture_id	= ZBIT_ID_NOPREFIX,
		.model_id	= ZBIT_ZB25D80C,
		.total_size	= SIZE_1MiB,
		.page_size	= 256,
		/* supports SFDP */
		/* OTP: 3 x 512B security registers; read 0x48; write 0x42, erase 0x44 */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP |
				  FEATURE_WRSR_EXT2 | FEATURE_WRSR2,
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
		.vendor		= "Zbit Semiconductor, Inc.",
		.name		= "ZB25VQ80/ZB25VQ80A",
		.bustype	= BUS_SPI,
		.manufacture_id	= ZBIT_ID_NOPREFIX,
		.model_id	= ZBIT_ZB25VQ80,
		.total_size	= SIZE_1MiB,
		.page_size	= 256,
		/* supports SFDP */
		/* OTP: 3 x 256B security registers; read 0x48; write 0x42, erase 0x44 */
		/* SRP1 exists on ZB25VQ80 only, so SRL is unmodeled */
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
		.voltage	= {MV_2300, MV_3600},
		.reg_bits	=
		{
			.srp	= {STATUS1, 7, RW},
			.bp	= {{STATUS1, 2, RW}, {STATUS1, 3, RW}, {STATUS1, 4, RW}},
			.tb	= {STATUS1, 5, RW},
			.sec	= {STATUS1, 6, RW},
			.cmp	= {STATUS2, 6, RW},
		},
		.decode_range	= DECODE_RANGE_SPI25,
	},

	{
		.vendor		= "Zbit Semiconductor, Inc.",
		.name		= "ZB25WQ80A",
		.bustype	= BUS_SPI,
		.manufacture_id	= ZBIT_ID_NOPREFIX,
		.model_id	= ZBIT_ZB25WQ80A,
		.total_size	= SIZE_1MiB,
		.page_size	= 256,
		/* supports SFDP */
		/* OTP: 3 x 512B security registers; read 0x48; write 0x42, erase 0x44 */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP |
				  FEATURE_WRSR_EXT2 | FEATURE_WRSR2,
		.tested		= TEST_OK_PREW,
		.probe		= PROBE_SPI_RDID,
		.probe_timing	= TIMING_ZERO,
		.block_erasers	= SPI_ERASERS_20_52_D8_60_C7(SIZE_1MiB),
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
        /*
         * https://semic-boutique.com/wp-content/uploads/2016/05/ZB25VQ16.pdf
         * The example chip was found in a YOGASLEEP ROHM sound machine:
         * https://yogasleep.com/products/rohm
         * Photos, etc. can be found at
         * https://github.com/stump-creek-technical-services-llc/hardware_hacking_YOGASLEEP_ROHM_3RUS1WTBU/blob/main/README.md#zbit-flash-rom
         */
		.vendor		= "Zbit Semiconductor, Inc.",
		.name		= "ZB25VQ16",
		.bustype	= BUS_SPI,
		.manufacture_id	= ZBIT_ID,
		.model_id	= ZBIT_ZB25VQ16,
		.total_size	= SIZE_2MiB,
		.page_size	= 256,
		.feature_bits	= FEATURE_WRSR_EWSR | FEATURE_WRSR_WREN,
		.tested		= TEST_OK_PREW,
		.probe		= PROBE_SPI_RDID,
		.probe_timing	= TIMING_ZERO,
		.block_erasers	=
		{
			{
				.eraseblocks = { {4 * KiB, 512} },
				.block_erase = SPI_BLOCK_ERASE_20,
			}, {
				.eraseblocks = { {32 * KiB, 64} },
				.block_erase = SPI_BLOCK_ERASE_52,
			}, {
				.eraseblocks = { {64 * KiB, 32} },
				.block_erase = SPI_BLOCK_ERASE_D8,
			}, {
				.eraseblocks = { {2 * MiB, 1} },
				.block_erase = SPI_BLOCK_ERASE_60,
			}, {
				.eraseblocks = { {2 * MiB, 1} },
				.block_erase = SPI_BLOCK_ERASE_C7,
			}
		},
		.printlock	= SPI_PRETTYPRINT_STATUS_REGISTER_PLAIN,
		.unlock		= SPI_DISABLE_BLOCKPROTECT,
		.write		= SPI_CHIP_WRITE256,
		.read		= SPI_CHIP_READ,
		.voltage	= {MV_2700, MV_3600},
	},

	{
		.vendor		= "Zbit Semiconductor, Inc.",
		.name		= "ZB25VQ16A",
		.bustype	= BUS_SPI,
		.manufacture_id	= ZBIT_ID_NOPREFIX,
		.model_id	= ZBIT_ZB25VQ16A,
		.total_size	= SIZE_2MiB,
		.page_size	= 256,
		/* supports SFDP */
		/* OTP: 3 x 256B security registers; read 0x48; write 0x42, erase 0x44 */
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
		.voltage	= {MV_2300, MV_3600},
		.reg_bits	=
		{
			.srp	= {STATUS1, 7, RW},
			.bp	= {{STATUS1, 2, RW}, {STATUS1, 3, RW}, {STATUS1, 4, RW}},
			.tb	= {STATUS1, 5, RW},
			.sec	= {STATUS1, 6, RW},
			.cmp	= {STATUS2, 6, RW},
		},
		.decode_range	= DECODE_RANGE_SPI25,
	},

	{
		.vendor		= "Zbit Semiconductor, Inc.",
		.name		= "ZB25VQ16E",
		.bustype	= BUS_SPI,
		.manufacture_id	= ZBIT_ID_NOPREFIX,
		.model_id	= ZBIT_ZB25VQ16E,
		.total_size	= SIZE_2MiB,
		.page_size	= 256,
		/* supports SFDP */
		/* OTP: 3 x 1024B security registers; read 0x48; write 0x42, erase 0x44 */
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
		.voltage	= {MV_2300, MV_3600},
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
		.vendor		= "Zbit Semiconductor, Inc.",
		.name		= "ZB25LQ16B",
		.bustype	= BUS_SPI,
		.manufacture_id	= ZBIT_ID_NOPREFIX,
		.model_id	= ZBIT_ZB25LQ16B,
		.total_size	= SIZE_2MiB,
		.page_size	= 256,
		/* supports SFDP */
		/* OTP: 3 security registers; read 0x48; write 0x42, erase 0x44 */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP | FEATURE_QPI |
				  FEATURE_WRSR_EXT2 | FEATURE_WRSR2 | FEATURE_WRSR3,
		.tested		= TEST_OK_PREW,
		.probe		= PROBE_SPI_RDID,
		.probe_timing	= TIMING_ZERO,
		.block_erasers	= SPI_ERASERS_20_52_D8_60_C7(SIZE_2MiB),
		.printlock	= SPI_PRETTYPRINT_STATUS_REGISTER_SRWD_SEC_TB_BP2_WELWIP,
		.unlock		= SPI_DISABLE_BLOCKPROTECT,
		.write		= SPI_CHIP_WRITE256,
		.read		= SPI_CHIP_READ,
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
		.vendor		= "Zbit Semiconductor, Inc.",
		.name		= "ZB25VQ32E",
		.bustype	= BUS_SPI,
		.manufacture_id	= ZBIT_ID_NOPREFIX,
		.model_id	= ZBIT_ZB25VQ32E,
		.total_size	= SIZE_4MiB,
		.page_size	= 256,
		/* supports SFDP */
		/* OTP: 3 x 1024B security registers; read 0x48; write 0x42, erase 0x44, read ID 0x4B */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP | FEATURE_QPI |
				  FEATURE_WRSR_EXT2 | FEATURE_WRSR2 | FEATURE_WRSR3,
		.tested		= TEST_OK_PREWB,
		.probe		= PROBE_SPI_RDID,
		.probe_timing	= TIMING_ZERO,
		.block_erasers	= SPI_ERASERS_20_52_D8_60_C7(SIZE_4MiB),
		.printlock	= SPI_PRETTYPRINT_STATUS_REGISTER_SRWD_SEC_TB_BP2_WELWIP,
		.unlock		= SPI_DISABLE_BLOCKPROTECT,
		.write		= SPI_CHIP_WRITE256,
		.read		= SPI_CHIP_READ,
		.voltage	= {MV_2300, MV_3600},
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
		.vendor		= "Zbit Semiconductor, Inc.",
		.name		= "ZB25VQ64/ZB25VQ64A/ZB25VQ64C/ZB25VQ64D",
		.bustype	= BUS_SPI,
		.manufacture_id	= ZBIT_ID_NOPREFIX,
		.model_id	= ZBIT_ZB25VQ64,
		.total_size	= SIZE_8MiB,
		.page_size	= 256,
		/* supports SFDP */
		/* OTP: 3 x 256B (VQ64, VQ64A) or 3 x 1024B (VQ64C, VQ64D) security registers; read 0x48; write 0x42, erase 0x44 */
		/* WPS is present on ZB25VQ64/ZB25VQ64A/ZB25VQ64C only, so it is unmodeled */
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
		},
		.decode_range	= DECODE_RANGE_SPI25,
	},

	{
		.vendor		= "Zbit Semiconductor, Inc.",
		.name		= "ZB25VQ128/ZB25VQ128E",
		.bustype	= BUS_SPI,
		.manufacture_id	= ZBIT_ID_NOPREFIX,
		.model_id	= ZBIT_ZB25VQ128,
		.total_size	= SIZE_16MiB,
		.page_size	= 256,
		/* supports SFDP */
		/* OTP: 3 x 256B (VQ128) or 3 x 1024B (VQ128E) security registers; read 0x48; write 0x42, erase 0x44 */
		/* ZB25VQ128 writes SR1 only with 0x01, so SR2 uses 0x31 */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP | FEATURE_QPI |
				  FEATURE_WRSR2 | FEATURE_WRSR3,
		.tested		= TEST_OK_PREW,
		.probe		= PROBE_SPI_RDID,
		.probe_timing	= TIMING_ZERO,
		.block_erasers	= SPI_ERASERS_20_52_D8_60_C7(SIZE_16MiB),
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

	{
		.vendor		= "Zbit Semiconductor, Inc.",
		.name		= "ZB25VQ128D",
		.bustype	= BUS_SPI,
		.manufacture_id	= ZBIT_ID_NOPREFIX,
		.model_id	= ZBIT_ZB25VQ128D,
		.total_size	= SIZE_16MiB,
		.page_size	= 256,
		/* supports SFDP */
		/* OTP: 3 x 1024B security registers; read 0x48; write 0x42, erase 0x44 */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP | FEATURE_QPI |
				  FEATURE_WRSR_EXT2 | FEATURE_WRSR2 | FEATURE_WRSR3,
		.tested		= TEST_OK_PREW,
		.probe		= PROBE_SPI_RDID,
		.probe_timing	= TIMING_ZERO,
		.block_erasers	= SPI_ERASERS_20_52_D8_60_C7(SIZE_16MiB),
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

	{
		.vendor		= "Zbit Semiconductor, Inc.",
		.name		= "ZB25LQ128C",
		.bustype	= BUS_SPI,
		.manufacture_id	= ZBIT_ID_NOPREFIX,
		.model_id	= ZBIT_ZB25LQ128C,
		.total_size	= SIZE_16MiB,
		.page_size	= 256,
		/* supports SFDP */
		/* OTP: 3 x 1024B security registers; read 0x48; write 0x42, erase 0x44 */
		.feature_bits	= FEATURE_WRSR_WREN | FEATURE_OTP | FEATURE_QPI |
				  FEATURE_WRSR_EXT2 | FEATURE_WRSR2 | FEATURE_WRSR3,
		.tested		= TEST_OK_PREW,
		.probe		= PROBE_SPI_RDID,
		.probe_timing	= TIMING_ZERO,
		.block_erasers	= SPI_ERASERS_20_52_D8_60_C7(SIZE_16MiB),
		.printlock	= SPI_PRETTYPRINT_STATUS_REGISTER_SRWD_SEC_TB_BP2_WELWIP,
		.unlock		= SPI_DISABLE_BLOCKPROTECT,
		.write		= SPI_CHIP_WRITE256,
		.read		= SPI_CHIP_READ,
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
