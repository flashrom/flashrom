#
# SPDX-License-Identifier: GPL-2.0-only
# SPDX-FileCopyrightText: 2020 Google LLC

test_srcs = files(
  'io_mock.c',
  'tests.c',
  'libusb_wraps.c',
  'libftdi_wraps.c',
  'serial_wraps.c',
  'helpers.c',
  'i2c_helper.c',
  'ft2232_spi.c',
  'flashrom.c',
  'libflashrom.c',
  'probe_spi.c',
  'spi25.c',
  'sfdp.c',
  'lifecycle.c',
  'layout.c',
  'chip.c',
  'chip_wp.c',
  'selfcheck.c',
  'io_real.c',
  'erase_func_algo.c',
  'udelay.c',
  'cli_output.c',
)

if not programmer.get('dummy').get('active')
  test_srcs += programmer.get('dummy').get('srcs')
endif

foreach p_name, p_data : programmer
  test_srcs += p_data.get('test_srcs')
endforeach

mocks = [
  '-Wl,--wrap=strdup',
  '-Wl,--wrap=physunmap',
  '-Wl,--wrap=physmap',
  '-Wl,--wrap=pcidev_init',
  '-Wl,--wrap=pcidev_readbar',
  '-Wl,--wrap=spi_send_command',
  '-Wl,--wrap=sio_write',
  '-Wl,--wrap=sio_read',
  '-Wl,--wrap=open',
  '-Wl,--wrap=open64',
  '-Wl,--wrap=__open64_2',
  '-Wl,--wrap=fcntl',
  '-Wl,--wrap=fcntl64',
  '-Wl,--wrap=ioctl',
  '-Wl,--wrap=read',
  '-Wl,--wrap=write',
  '-Wl,--wrap=fopen',
  '-Wl,--wrap=fopen64',
  '-Wl,--wrap=fdopen',
  '-Wl,--wrap=fwrite',
  '-Wl,--wrap=fflush',
  '-Wl,--wrap=stat',
  '-Wl,--wrap=stat64',
  '-Wl,--wrap=__xstat',
  '-Wl,--wrap=__xstat64',
  '-Wl,--wrap=fstat',
  '-Wl,--wrap=fstat64',
  '-Wl,--wrap=__fstat50',
  '-Wl,--wrap=__fxstat',
  '-Wl,--wrap=__fxstat64',
  '-Wl,--wrap=fileno',
  '-Wl,--wrap=fsync',
  '-Wl,--wrap=fread',
  '-Wl,--wrap=fgets',
  '-Wl,--wrap=fprintf',
  '-Wl,--wrap=fclose',
  '-Wl,--wrap=feof',
  '-Wl,--wrap=ferror',
  '-Wl,--wrap=clearerr',
  '-Wl,--wrap=setvbuf',
  '-Wl,--wrap=rget_io_perms',
  '-Wl,--wrap=OUTB',
  '-Wl,--wrap=INB',
  '-Wl,--wrap=OUTW',
  '-Wl,--wrap=INW',
  '-Wl,--wrap=OUTL',
  '-Wl,--wrap=INL',
  '-Wl,--wrap=tcgetattr',
  '-Wl,--wrap=tcsetattr',
  '-Wl,--wrap=serialport_openserport',
  '-Wl,--wrap=serialport_flush_incoming',
  '-Wl,--wrap=serialport_shutdown',
  '-Wl,--wrap=serialport_read',
  '-Wl,--wrap=serialport_write',
  '-Wl,--wrap=usb_dev_get_by_vid_pid_number',
  '-Wl,--wrap=libusb_init',
  '-Wl,--wrap=libusb_set_debug',
  '-Wl,--wrap=libusb_set_option',
  '-Wl,--wrap=libusb_open',
  '-Wl,--wrap=libusb_set_auto_detach_kernel_driver',
  '-Wl,--wrap=libusb_detach_kernel_driver',
  '-Wl,--wrap=libusb_attach_kernel_driver',
  '-Wl,--wrap=libusb_open_device_with_vid_pid',
  '-Wl,--wrap=libusb_get_device',
  '-Wl,--wrap=libusb_get_device_list',
  '-Wl,--wrap=libusb_free_device_list',
  '-Wl,--wrap=libusb_get_bus_number',
  '-Wl,--wrap=libusb_get_port_numbers',
  '-Wl,--wrap=libusb_get_device_address',
  '-Wl,--wrap=libusb_get_device_descriptor',
  '-Wl,--wrap=libusb_get_config_descriptor',
  '-Wl,--wrap=libusb_get_active_config_descriptor',
  '-Wl,--wrap=libusb_free_config_descriptor',
  '-Wl,--wrap=libusb_get_configuration',
  '-Wl,--wrap=libusb_set_configuration',
  '-Wl,--wrap=libusb_claim_interface',
  '-Wl,--wrap=libusb_control_transfer',
  '-Wl,--wrap=libusb_bulk_transfer',
  '-Wl,--wrap=libusb_release_interface',
  '-Wl,--wrap=libusb_ref_device',
  '-Wl,--wrap=libusb_unref_device',
  '-Wl,--wrap=libusb_close',
  '-Wl,--wrap=libusb_alloc_transfer',
  '-Wl,--wrap=libusb_submit_transfer',
  '-Wl,--wrap=libusb_free_transfer',
  '-Wl,--wrap=libusb_handle_events_timeout',
  '-Wl,--wrap=libusb_exit',
  '-Wl,--wrap=ftdi_init',
  '-Wl,--wrap=ftdi_set_interface',
  '-Wl,--wrap=ftdi_usb_open_desc',
  '-Wl,--wrap=ftdi_usb_find_all',
  '-Wl,--wrap=ftdi_usb_open_dev',
  '-Wl,--wrap=ftdi_list_free',
  '-Wl,--wrap=ftdi_usb_reset',
  '-Wl,--wrap=ftdi_set_latency_timer',
  '-Wl,--wrap=ftdi_set_bitmode',
  '-Wl,--wrap=ftdi_write_data',
  '-Wl,--wrap=ftdi_read_data',
  '-Wl,--wrap=ftdi_usb_close',
  '-Wl,--wrap=ftdi_get_error_string',
  '-Wl,--gc-sections',
]

# The unit tests replace functions with mocks using the --wrap option of GNU
# compatible linkers. Other linkers, such as the one on macOS, do not have it.
if cc.has_link_argument('-Wl,--wrap=strdup')
  threads_dep = dependency('threads')

  flashrom_tests = executable('flashrom_unit_tests',
    test_srcs,
    c_args : [
      cargs,
      '-ffunction-sections',
      '-fdata-sections',
      '-U_FORTIFY_SOURCE',
      '-DFLASHROM_TEST',
    ],
    export_dynamic : true,
    link_args : mocks + link_args,
    dependencies : [cmocka_dep, flashrom_test_dep, threads_dep],
  )
  test('cmocka test flashrom', flashrom_tests)

  if get_option('llvm_cov').enabled()
    run_target('llvm-cov-tests', command : ['../scripts/llvm-cov', flashrom_tests])
  endif
elif get_option('tests').enabled()
  error('The unit tests need a linker that supports --wrap')
else
  warning('Linker does not support --wrap, not building flashrom_unit_tests')
endif

# Creating a second test executable which runs tests as if it is an external
# flashrom client using libflashrom via public API.

client_test_srcs = files(
  'external_client.c',
  'client_tests.c',
  )

flashrom_client_tests = executable('flashrom_client_tests',
  client_test_srcs,
  export_dynamic : true,
  dependencies : [cmocka_dep, libflashrom_test_dep],
)
test('flashrom client tests', flashrom_client_tests)
