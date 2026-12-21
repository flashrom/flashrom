/*
 * SPDX-License-Identifier: GPL-2.0-only
 * SPDX-FileCopyrightText: 2020 Google LLC
 */

#ifndef TESTS_H
#define TESTS_H

#include <fcntl.h>
#include <include/test.h>

/* helpers.c */
void address_to_bits_test_success(void **state);
void bitcount_test_success(void **state);
void minmax_test_success(void **state);
void strcat_realloc_test_success(void **state);
void tolower_string_test_success(void **state);
void reverse_byte_test_success(void **state);
void reverse_bytes_test_success(void **state);
void parse_voltage_success(void **state);
void parse_voltage_invalid(void **state);
void parse_usbpath_success(void** state);
void parse_usbpath_invalid(void** state);

/* i2c_helper.c */
void i2c_require_allow_brick_yes_test_success(void **state);
void i2c_require_allow_brick_absent_test_success(void **state);
void i2c_require_allow_brick_invalid_test_success(void **state);

/* flashrom.c */
void flashbuses_to_text_test_success(void **state);

/* libflashrom.c */
void flashrom_set_log_callback_test_success(void **state);
void flashrom_set_log_callback_v2_test_success(void **state);
void flashrom_set_log_level_test_success(void **state);
void flashrom_supported_programmers_test_success(void **state);
void probe_v2_error_code_propagation(void **state);
void flashrom_layout_compare_test_success(void **state);

/* spi25.c */
void spi_write_enable_test_success(void **state);
void spi_write_disable_test_success(void **state);
void default_spi_read_test_success(void **state);
void probe_spi_rdid_test_success(void **state);
void probe_spi_rdid4_test_success(void **state);
void probe_spi_rems_test_success(void **state);
void probe_spi_res1_test_success(void **state);
void probe_spi_res2_test_success(void **state);
void probe_spi_at25f_test_success(void **state);
void probe_spi_st95_test_success(void **state); /* spi95.c */

/* sfdp.c */
void sfdp_mx25l6406e_test_success(void **state);
void sfdp_mx25l25635f_no_4ba_info_rejected(void **state);
void sfdp_gd25q256d_test_success(void **state);
void sfdp_4ba_enter_wren_test_success(void **state);
void sfdp_4ba_bank_register_test_success(void **state);
void sfdp_4ba_ext_addr_register_test_success(void **state);
void sfdp_4ba_enter_without_exit_rejected(void **state);
void sfdp_4ba_read_b7_test_success(void **state);
void sfdp_4ba_read_b7_wren_test_success(void **state);
void sfdp_4ba_read_bank_register_test_success(void **state);
void sfdp_4ba_read_ext_addr_register_test_success(void **state);
void sfdp_page_size_test_success(void **state);
void sfdp_page_size_implausible_use_default(void **state);
void sfdp_4ba_read_native_test_success(void **state);
void sfdp_4ba_erase_native_test_success(void **state);
void sfdp_4ba_erase_ext_addr_register_test_success(void **state);
void sfdp_4ba_erase_3byte_master_test_success(void **state);
void sfdp_4ba_write_native_test_success(void **state);
void sfdp_4ba_write_ext_addr_register_test_success(void **state);
void sfdp_4ba_instructions_test_success(void **state);
void sfdp_4ba_instructions_ignored(void **state);
void sfdp_4ba_erasers_test_success(void **state);
void sfdp_4ba_erasers_missing_dword_ignored(void **state);
void sfdp_no_signature_rejected(void **state);
void sfdp_unknown_major_revision_rejected(void **state);
void sfdp_summary_test_success(void **state);
void sfdp_summary_no_signature(void **state);
void sfdp_summary_unknown_revision(void **state);
void sfdp_check_chip_support(void **state);
void sfdp_check_chip_revision(void **state);
void sfdp_check_chip_fingerprint(void **state);
void sfdp_select_chip_by_table_length(void **state);

/* probe_spi.c */
void probe_jedec_rdid3_fixed_chipname(void **state);
void probe_jedec_rdid3_try_all_flashchips(void **state);
void probe_jedec_rdid3_no_matches_found(void **state);
void probe_jedec_res1_fixed_chipname(void **state);
void probe_jedec_res1_try_all_flashchips(void **state);
void probe_jedec_res1_no_matches_found(void **state);
void probe_jedec_res2_fixed_chipname(void **state);
void probe_jedec_res2_try_all_flashchips(void **state);
void probe_jedec_res2_no_matches_found(void **state);
void probe_jedec_rdid4_fixed_chipname(void **state);
void probe_jedec_rdid4_try_all_flashchips(void **state);
void probe_jedec_rdid4_no_matches_found(void **state);
void probe_big_spansion_fixed_chipname(void **state);
void probe_big_spansion_try_all_flashchips(void **state);
void probe_big_spansion_no_matches_found(void **state);
void probe_st95_fixed_chipname(void **state);
void probe_st95_try_all_flashchips(void **state);
void probe_st95_no_matches_found(void **state);
void probe_at25f_rdid_fixed_chipname(void **state);
void probe_at25f_rdid_try_all_flashchips(void **state);
void probe_at25f_rdid_no_matches_found(void **state);
void probe_jedec_rems_fixed_chipname(void **state);
void probe_jedec_rems_try_all_flashchips(void **state);
void probe_jedec_rems_no_matches_found(void **state);

/* lifecycle.c */
void dummy_basic_lifecycle_test_success(void **state);
void dummy_probe_lifecycle_test_success(void **state);
void dummy_probe_v2_one_match_for_W25Q128FV(void **state);
void dummy_probe_v2_six_matches_for_MX25L6436(void **state);
void dummy_probe_v2_sfdp_detection_for_MX25L6436(void **state);
void dummy_probe_v2_no_matches_found(void **state);
void dummy_probe_variable_size_test_success(void **state);
void dummy_init_fails_unhandled_param_test_success(void **state);
void dummy_init_success_invalid_param_test_success(void **state);
void dummy_init_success_unhandled_param_test_success(void **state);
void dummy_null_prog_param_test_success(void **state);
void dummy_all_buses_test_success(void **state);
void dummy_freq_param_init(void **state);
void dummy_probe_and_read(void **state);
void dummy_probe_and_write(void **state);
void dummy_probe_and_erase(void **state);
void dummy_probe_and_read_repeated(void **state);
void dummy_probe_and_checksum(void **state);
void nicrealtek_basic_lifecycle_test_success(void **state);
void raiden_debug_basic_lifecycle_test_success(void **state);
void raiden_debug_targetAP_basic_lifecycle_test_success(void **state);
void raiden_debug_targetEC_basic_lifecycle_test_success(void **state);
void raiden_debug_target0_basic_lifecycle_test_success(void **state);
void raiden_debug_target1_basic_lifecycle_test_success(void **state);
void raiden_debug_v2_read_response_batched_test_success(void **state);
void raiden_debug_v2_write_only_test_success(void **state);
void dediprog_basic_lifecycle_test_success(void **state);
void linux_mtd_probe_lifecycle_test_success(void **state);
void linux_spi_probe_lifecycle_test_success(void **state);
void parade_lspcon_basic_lifecycle_test_success(void **state);
void parade_lspcon_no_allow_brick_test_success(void **state);
void mediatek_i2c_spi_basic_lifecycle_test_success(void **state);
void mediatek_i2c_no_allow_brick_test_success(void **state);
void realtek_mst_basic_lifecycle_test_success(void **state);
void realtek_mst_no_allow_brick_test_success(void **state);
void ch341a_spi_basic_lifecycle_test_success(void **state);
void ch341a_spi_probe_lifecycle_test_success(void **state);
void ch341a_spi_fault_wrapped_basic_test_success(void **state);
void ch341a_spi_fault_wrapped_probe_test_success(void **state);
void ch347_spi_basic_lifecycle_test_success(void **state);
void ch347_spi_probe_lifecycle_test_success(void **state);
void ch347_spi_fault_wrapped_basic_test_success(void **state);
void ch347_spi_fault_wrapped_probe_test_success(void **state);
void buspirate_spi_init_fails_invalid_param_test_success(void **state);
void spidriver_probe_lifecycle_test_success(void **state);
void spidriver_init_fails_unknown_device_test_success(void **state);
void spidriver_init_fails_invalid_param_test_success(void **state);
void nv_sma_spi_basic_lifecycle_test_success(void **state);
void nv_sma_spi_init_fails_device_not_found_test_success(void **state);
void nv_sma_spi_init_fails_invalid_cs_test_success(void **state);
void fault_basic_lifecycle_test_success(void **state);
void fault_init_missing_backend_test_success(void **state);
void fault_init_self_wrap_test_success(void **state);
void fault_init_unknown_backend_test_success(void **state);
void fault_probe_lifecycle_test_success(void **state);
void fault_probe_and_read_test_success(void **state);
void fault_all_fault_params_test_success(void **state);
void fault_deterministic_seed_test_success(void **state);
void ft2232_spi_basic_lifecycle_test_success(void **state);
void ft2232_spi_lifecycle_test_usbpath_success(void **state);
void ft2232_spi_init_fails_usbpath_no_match(void **state);
void ft2232_spi_init_fails_invalid_usbpath(void **state);

/* layout.c */
void included_regions_dont_overlap_test_success(void **state);
void included_regions_overlap_test_success(void **state);
void region_not_included_overlap_test_success(void **state);
void layout_pass_sanity_checks_test_success(void **state);
void layout_region_invalid_address_test_success(void **state);
void layout_region_invalid_range_test_success(void **state);

/* chip.c */
void erase_chip_test_success(void **state);
void erase_chip_with_progress(void **state);
void erase_chip_with_dummyflasher_test_success(void **state);
void erase_chip_dual_die_c2(void **state);
void read_chip_test_success(void **state);
void read_chip_with_progress(void **state);
void read_chip_with_dummyflasher_test_success(void **state);
void write_chip_test_success(void **state);
void write_chip_with_progress(void **state);
void write_chip_with_dummyflasher_test_success(void **state);
void write_chip_feature_no_erase(void **state);
void write_chip_feature_no_erase_with_progress(void **state);
void chip_without_erasers_no_erase_no_write(void **state);
void chip_without_erasers_no_erase_no_write_with_progress(void **state);
void chip_without_erasers_read(void **state);
void chip_without_erasers_read_with_progress(void **state);
void write_nonaligned_region_with_dummyflasher_test_success(void **state);
void verify_chip_test_success(void **state);
void verify_chip_with_dummyflasher_test_success(void **state);
void erase_chip_bad_status_test(void **state);
void read_chip_bad_status_test(void **state);
void write_chip_bad_status_test(void **state);
void chip_voltage_mismatch_test(void **state);

/* chip_wp.c */
void invalid_wp_range_dummyflasher_test_success(void **state);
void set_wp_range_dummyflasher_test_success(void **state);
void switch_wp_mode_dummyflasher_test_success(void **state);
void wp_init_from_status_dummyflasher_test_success(void **state);
void full_chip_erase_with_wp_dummyflasher_test_success(void **state);
void partial_chip_erase_with_wp_dummyflasher_test_success(void **state);
void wp_get_register_values_and_masks(void **state);
void fudan_fm25w128_wp_decode_test_success(void **state);

/* selfcheck.c */
void selfcheck_programmer_table(void **state);
void selfcheck_flashchips_table(void **state);
void selfcheck_eraseblocks(void **state);
void selfcheck_board_matches_table(void **state);

/* erase_func_algo.c */
struct CMUnitTest *get_erase_func_algo_tests(size_t *num_tests);
struct CMUnitTest *get_erase_protected_region_algo_tests(size_t *num_tests);
void erase_function_algo_test_success(void **state);
void write_function_algo_test_success(void **state);

/* udelay.c */
void udelay_test_short(void **state);

/* cli_output.c */
void cli_output_color_wanted_test(void **state);

#endif /* TESTS_H */
