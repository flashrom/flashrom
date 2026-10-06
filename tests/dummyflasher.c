/*
 * SPDX-License-Identifier: GPL-2.0-only
 * SPDX-FileCopyrightText: 2021 Google LLC
 */

#include "lifecycle.h"
#include "read_extended.h"

#if CONFIG_DUMMY == 1
void dummy_basic_lifecycle_test_success(void **state)
{
	run_basic_lifecycle(state, NULL, &programmer_dummy, "bus=parallel+lpc+fwh+spi+prog");
}

void dummy_probe_lifecycle_test_success(void **state)
{
	const char *expected_matched_names[1] = {"W25Q128.V"};
	run_probe_v2_lifecycle(state, NULL, &programmer_dummy, "bus=spi,emulate=W25Q128FV", "W25Q128.V",
				expected_matched_names, 1);
}

void dummy_probe_v2_one_match_for_W25Q128FV(void **state)
{
	const char *expected_matched_names[1] = {"W25Q128.V"};
	run_probe_v2_lifecycle(state, NULL, &programmer_dummy, "bus=spi,emulate=W25Q128FV",
				NULL, /* any chip name */
				expected_matched_names, 1);
}

void dummy_probe_v2_six_matches_for_MX25L6436(void **state)
{
	const char *expected_matched_names[6] = {"MX25L6405",
						 "MX25L6405D",
						 "MX25L6406E/MX25L6408E",
						 "MX25L6436E/MX25L6445E/MX25L6465E",
						 "MX25L6473E",
						 "MX25L6473F"};
	run_probe_v2_lifecycle(state, NULL, &programmer_dummy, "bus=spi,emulate=MX25L6436",
				NULL, /* any chip name */
				expected_matched_names, 6);
}

void dummy_probe_v2_sfdp_detection_for_MX25L6436(void **state)
{
	const char *expected_matched_names[1] = {"SFDP-capable chip"};
	run_probe_v2_lifecycle(state, NULL, &programmer_dummy, "bus=spi,emulate=MX25L6436",
				"SFDP-capable chip",
				expected_matched_names, 1);
}

void dummy_probe_v2_no_matches_found(void **state)
{
	run_probe_v2_lifecycle(state, NULL, &programmer_dummy, "bus=spi,emulate=MX25L6436",
				"NONEXISTENT", NULL /* no matched names */, 0);
}

void dummy_probe_variable_size_test_success(void **state)
{
	const char *expected_matched_names[1] = {"Opaque flash chip"};
	run_probe_v2_lifecycle(state, NULL, &programmer_dummy, "size=8388608,emulate=VARIABLE_SIZE", "Opaque flash chip",
				expected_matched_names, 1);
}

void dummy_init_fails_unhandled_param_test_success(void **state)
{
	/*
	 * Programmer init should fail due to `dummy_init` failure caused by
	 * invalid value of `emulate` param. There is unhandled param left
	 * at the end of param string.
	 */
	run_init_error_path(state, NULL, &programmer_dummy, "bus=spi,emulate=INVALID,unhandled=value", 1);
}

void dummy_init_success_invalid_param_test_success(void **state)
{
	/*
	 * Programmer init should fail despite of the fact that `dummy_init`
	 * is successful, due to invalid param at the end of param string.
	 */
	run_init_error_path(state, NULL, &programmer_dummy,
				"bus=spi,emulate=W25Q128FV,invalid=value", ERROR_FLASHROM_FATAL);
}

void dummy_init_success_unhandled_param_test_success(void **state)
{
	/*
	 * Programmer init should fail despite of the fact that `dummy_init`
	 * is successful, due to unhandled param at the end of param string.
	 * Unhandled param `voltage` is not used for dummyflasher.
	 */
	run_init_error_path(state, NULL, &programmer_dummy,
				"bus=spi,emulate=W25Q128FV,voltage=3.5V", ERROR_FLASHROM_FATAL);
}

void dummy_null_prog_param_test_success(void **state)
{
	run_basic_lifecycle(state, NULL, &programmer_dummy, NULL);
}

void dummy_all_buses_test_success(void **state)
{
	run_basic_lifecycle(state, NULL, &programmer_dummy, "bus=lpc+fwh");
	run_basic_lifecycle(state, NULL, &programmer_dummy, "bus=spi");
	run_basic_lifecycle(state, NULL, &programmer_dummy, "bus=prog");
	run_basic_lifecycle(state, NULL, &programmer_dummy, "bus=parallel+fwh+prog");
	run_basic_lifecycle(state, NULL, &programmer_dummy, "bus=spi+prog");
	run_basic_lifecycle(state, NULL, &programmer_dummy, "bus=parallel+lpc+spi");
}

void dummy_freq_param_init(void **state)
{
	run_basic_lifecycle(state, NULL, &programmer_dummy, "bus=spi,freq=12Hz");
	run_basic_lifecycle(state, NULL, &programmer_dummy, "bus=spi,freq=123KHz");
	run_basic_lifecycle(state, NULL, &programmer_dummy, "bus=spi,freq=345MHz");
	run_basic_lifecycle(state, NULL, &programmer_dummy, "bus=spi,freq=8000MHz");
	/* Valid values for freq param are within the range [1Hz, 8000Mhz] */
	run_init_error_path(state, NULL, &programmer_dummy, "bus=spi,freq=0Hz", 0x1);
	run_init_error_path(state, NULL, &programmer_dummy, "bus=spi,freq=8001Mhz", 0x1);
}

/*
 * Initialize the programmer and probe, failing the test if either step returns an error,
 * the probed chip is not the expected one, or its size is not the expected size.
 */
static void dummy_test_init_and_probe(struct flashrom_flashctx *flashctx,
					struct flashrom_programmer *flashprog)
{
	const char *param = "bus=spi,emulate=W25Q128FV";
	const unsigned long chip_size = 16384 * KiB; // emulated chip size
	const char **all_matched_names = NULL;

	printf("Testing flashrom_programmer_init for programmer=%s with param=%s ...\n",
		programmer_dummy.name, param);
	assert_int_equal(0, flashrom_programmer_init(&flashprog, programmer_dummy.name, param));
	printf("... flashrom_programmer_init for programmer=%s with param=%s successful\n",
		programmer_dummy.name, param);

	printf("Testing flashrom_flash_probe_v2 for programmer=%s ... \n", programmer_dummy.name);
	assert_int_equal(1, flashrom_flash_probe_v2(flashctx, &all_matched_names,
							flashprog, NULL));
	assert_int_equal(0, strcmp("W25Q128.V", all_matched_names[0]));

	assert_int_equal(chip_size, flashrom_flash_getsize(flashctx));
	printf("... flashrom_flash_probe_v2 for programmer=%s successful\n", programmer_dummy.name);

	flashrom_data_free(all_matched_names);
}

/*
 * Shuts down the programmer and frees memory for layout and chip in flash context.
 */
static void dummy_test_shutdown(struct flashrom_flashctx *flashctx,
				struct flashrom_programmer *flashprog)
{
	printf("Testing flashrom_programmer_shutdown for programmer=%s ...\n", programmer_dummy.name);
	assert_int_equal(0, flashrom_programmer_shutdown(flashprog));
	printf("... flashrom_programmer_shutdown for programmer=%s successful\n", programmer_dummy.name);

	io_mock_register(NULL);

	flashrom_flash_release(flashctx);
}

void dummy_probe_and_read(void **state)
{
	(void) state; /* unused */

	struct flashrom_programmer *flashprog = NULL;
	struct flashrom_flashctx *flashctx = NULL;
	assert_int_equal(0, flashrom_create_context(&flashctx));

	dummy_test_init_and_probe(flashctx, flashprog);

	const unsigned long image_size = 16384 * KiB;
	unsigned char *buf = calloc(image_size, sizeof(unsigned char));
	assert_non_null(buf);

	printf("Testing flashrom_image_read ...\n");
	assert_int_equal(0, flashrom_image_read(flashctx, buf, image_size));
	printf("... flashrom_image_read is successful.\n");

	free(buf);

	dummy_test_shutdown(flashctx, flashprog);
}

void dummy_probe_and_write(void **state)
{
	(void) state; /* unused */

	struct flashrom_programmer *flashprog = NULL;
	struct flashrom_flashctx *flashctx = NULL;
	assert_int_equal(0, flashrom_create_context(&flashctx));

	dummy_test_init_and_probe(flashctx, flashprog);

	const unsigned long image_size = 16384 * KiB;
	uint8_t *const newcontents = malloc(image_size);
	assert_non_null(newcontents);

	printf("Testing flashrom_image_write ...\n");
	assert_int_equal(0, flashrom_image_write(flashctx, newcontents, image_size, NULL));
	printf("... flashrom_image_write is successful.\n");

	free(newcontents);

	dummy_test_shutdown(flashctx, flashprog);
}

void dummy_probe_and_erase(void **state)
{
	(void) state; /* unused */

	struct flashrom_programmer *flashprog = NULL;
	struct flashrom_flashctx *flashctx = NULL;
	assert_int_equal(0, flashrom_create_context(&flashctx));

	dummy_test_init_and_probe(flashctx, flashprog);

	printf("Testing flashrom_flash_erase ...\n");
	assert_int_equal(0, flashrom_flash_erase(flashctx));
	printf("... flashrom_flash_erase is successful.\n");

	dummy_test_shutdown(flashctx, flashprog);
}

void dummy_probe_and_read_repeated(void **state)
{
	(void) state; /* unused */

	struct flashrom_programmer *flashprog = NULL;
	struct flashrom_flashctx *flashctx = NULL;
	assert_int_equal(0, flashrom_create_context(&flashctx));

	dummy_test_init_and_probe(flashctx, flashprog);

	const int read_count = 3;
	unsigned char *result_buf = NULL;
	size_t result_size = 0;

	printf("Testing read_repeated with count=%d ...\n", read_count);
	assert_int_equal(0, read_repeated(flashctx, read_count, &result_buf, &result_size));
	printf("... read_repeated successful, size=%zu.\n", result_size);

	assert_non_null(result_buf);
	assert_true(result_size > 0);

	flashrom_data_free(result_buf);

	dummy_test_shutdown(flashctx, flashprog);
}

#if CONFIG_WITH_CRYPTO == 1
void dummy_probe_and_checksum(void **state)
{
	(void) state; /* unused */

	struct flashrom_programmer *flashprog = NULL;
	struct flashrom_flashctx *flashctx = NULL;
	assert_int_equal(0, flashrom_create_context(&flashctx));

	dummy_test_init_and_probe(flashctx, flashprog);

	/* SHA256 of the erased 16 MiB emulated chip (all 0xff) */
	const char *erased = "dffab0dd410657cb30c7b2fd7f2586a4792e8472e58882b3532581f8111a646d";
	const char *erased_upper = "DFFAB0DD410657CB30C7B2FD7F2586A4792E8472E58882B3532581F8111A646D";
	const char *wrong = "0000000000000000000000000000000000000000000000000000000000000000";

	printf("Testing read_extended_sha256 ...\n");
	/* No expected digest: print only */
	assert_int_equal(0, read_extended_sha256(flashctx, NULL));
	/* Same digest in lower and upper case, the comparison ignores case */
	assert_int_equal(0, read_extended_sha256(flashctx, erased));
	assert_int_equal(0, read_extended_sha256(flashctx, erased_upper));
	assert_int_not_equal(0, read_extended_sha256(flashctx, wrong));
	printf("... read_extended_sha256 successful.\n");

	dummy_test_shutdown(flashctx, flashprog);
}
#else
	SKIP_TEST(dummy_probe_and_checksum)
#endif /* CONFIG_WITH_CRYPTO */

#else
	SKIP_TEST(dummy_basic_lifecycle_test_success)
	SKIP_TEST(dummy_probe_lifecycle_test_success)
	SKIP_TEST(dummy_probe_v2_one_match_for_W25Q128FV)
	SKIP_TEST(dummy_probe_v2_six_matches_for_MX25L6436)
	SKIP_TEST(dummy_probe_v2_sfdp_detection_for_MX25L6436)
	SKIP_TEST(dummy_probe_v2_no_matches_found)
	SKIP_TEST(dummy_probe_variable_size_test_success)
	SKIP_TEST(dummy_init_fails_unhandled_param_test_success)
	SKIP_TEST(dummy_init_success_invalid_param_test_success)
	SKIP_TEST(dummy_init_success_unhandled_param_test_success)
	SKIP_TEST(dummy_null_prog_param_test_success)
	SKIP_TEST(dummy_all_buses_test_success)
	SKIP_TEST(dummy_freq_param_init)
	SKIP_TEST(dummy_probe_and_read)
	SKIP_TEST(dummy_probe_and_write)
	SKIP_TEST(dummy_probe_and_erase)
	SKIP_TEST(dummy_probe_and_read_repeated)
	SKIP_TEST(dummy_probe_and_checksum)
#endif /* CONFIG_DUMMY */
