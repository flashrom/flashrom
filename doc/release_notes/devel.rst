===============================
Recent development (unreleased)
===============================

This document describes the major changes that are expected to be included in
the next release of flashrom and which are currently only available by source
code checkout (see :doc:`../dev_guide/building_from_source`). These changes
may be further revised before the next release.

CLI updates
===========

Colored errors and warnings
---------------------------

The classic CLI prints error messages in red and warnings in yellow when the
output is a terminal. Set the ``NO_COLOR`` environment variable to a non-empty
value to disable it. The log file written by ``-o`` is never colored. Color
output is not implemented on Windows.

Chip voltage warning
--------------------

After probing, flashrom warns when the programmer drives a voltage outside the
chip's supply range, for example a 1.8 V chip on a CH347, which runs its I/O at
3.3 V. Such a chip answers the probe but can be damaged by a full read or write
at that level. The check covers CH347, Dediprog and PICkit2 (the level set with
``voltage=``) and J-Link (the measured target voltage).

Forced reads use the regular read path
--------------------------------------

A forced read (``-f -r -c <chipname>``) now runs through the same code as any
other read. Options that were silently ignored for it before, such as
``--layout`` with ``--include`` and ``--progress``, now take effect. Operations
that were silently skipped, such as the write protection options, are now
rejected with an error, because a forced chip can only be read.

Handle negative error codes
---------------------------

Convert all internal negative error code to ``1`` right before exiting.
Now ``0`` is always returned on success and positive number on error.

Platform updates
================

FreeBSD
-------

The internal programmer now finds the SMBIOS tables on UEFI systems by asking
the loader for the entry point, so board matching and laptop detection work
there. MSR access uses ``cpuctl(4)`` from the base system instead of the
retired ``devcpu`` port. The ``internal`` programmer is offered on non-x86
FreeBSD hosts, matching Linux.

FreeBSD requirements are updated on the manpage and in the ``doc/user_docs``.

Programmers updates
===================

ft2232_spi
----------

Device now can be speficied by USB port path.

It was previously not possible to specify a device in case of collision in serial/description,
for example between multiples of the same device with blank EEPROM. now it is possible to select
by USB bus & port path.

Example::

  flashrom -p ft2232_spi:type=4232H,usbpath=1-1.4.2 -r -c W25Q80BV/W25Q80DV -r dump.bin

linux_mtd
---------

Unsupported lock ioctls is now treated as no WP support.

Previously, a write through a driver without locking support emitted
``linux_mtd_wp_read_cfg: ioctl: Operation not supported``, which read like a fault
but only meant the device had no write protection to report.

Now linux_mtd returns ``FLASHROM_WP_ERR_CHIP_UNSUPPORTED`` when the ioctl is unimplemented and
keep the error path for ioctls that genuinely failed.

``--wp-status`` on an intel-spi device now reports ``WP operations are not
implemented for this chip`` rather than a read failure.

Removed programmers
-------------------

* ``ni845x_spi``.
  It was gated to 32-bit Windows and linked against a proprietary
  National Instruments library that ships for no other platform, so the
  hardware has never been usable anywhere else.

  It has been disabled by default all the time and was not built or
  tested by CI scripts.

* ``rayer_spi``.
  It bit-banged SPI over a PC
  parallel port (RayeR cable, Altera ByteBlasterMV, Atmel STK200/300, Macraigor
  Wiggler, Xilinx Parallel Cable III, and SPI Tiny Tools hardware). Parallel
  ports are absent from modern hardware, and the driver required raw x86 I/O port
  access, restricting it to legacy x86 hosts.

* ``atapromise``.
  It reflashed the option ROM
  on Promise PDC2026x ATA/RAID PCI cards via raw x86 port I/O and was capped at
  32 kB by the tested card wiring. The hardware is obsolete and legacy hosts
  already ship a flashrom that supports it.

* ``gfxnvidia``.
  It reflashed the parallel
  flash on old NVIDIA graphics cards through a memory-mapped PCI BAR. The
  hardware is obsolete and legacy hosts already ship a flashrom that supports it.

* ``satasii``.
  It reflashed the parallel flash
  on Silicon Image SATA/IDE PCI controllers through a memory-mapped PCI BAR.
  The hardware is obsolete and legacy hosts already ship a flashrom that
  supports it.

* ``nicnatsemi``.
  It reflashed the socketed
  parallel boot ROM on National Semiconductor DP838* PCI network cards through
  raw x86 port I/O. The hardware is obsolete and legacy hosts already ship a
  flashrom that supports it.

* ``drkaiser``.
  It reflashed the parallel
  flash on Dr. Kaiser PC-Waechter PCI cards through a memory-mapped PCI BAR.
  The hardware is obsolete and legacy hosts already ship a flashrom that
  supports it.

* ``satamv``.
  It reflashed the parallel flash
  on Marvell 88SX70xx/88SX60xx SATA PCI controllers through raw x86 port I/O.
  The hardware is obsolete and legacy hosts already ship a flashrom that supports it.

* ``atahpt``.
  It reflashed the option ROM on
  HighPoint ATA/RAID PCI controllers through raw x86 port I/O. The hardware is
  obsolete and legacy hosts already ship a flashrom that supports it.

* ``it8212``.
  It reflashed the flash on ITE
  IT8212F ATA/RAID PCI controllers through a memory-mapped PCI BAR. The
  hardware is obsolete and legacy hosts already ship a flashrom that supports it.

* ``developerbox_spi``.
  It drove the on-board
  SPI flash of the Socionext SynQuacer DeveloperBox for recovery. The board is
  end-of-life with a negligible install base, so nothing in current use depends on it.

Platform support
================

DOS support is removed
----------------------

flashrom no longer builds for DOS. The DJGPP target needed its own
DPMI physical memory mapping, port I/O wrappers and delay loop, none of
which was shared with any other platform or covered by CI.

DMI support
===========

New capabilities added:

* Validate SMBIOS entry-point bounds
* Decode SMBIOS 2.1 and 3.0 entry points
* Locate the SMBIOS entry point via the loader on FreeBSD
* Accept the SMBIOS 2.1 entry point length erratum
* Recognise SMBIOS 3 chassis types, such as Convertible, Detachable, IoT Gateway, Embedded PC, Mini PC and Stick PC.

SFDP support for 4-byte instructions
====================================

* Support chips over 16 MiB via the 4-Byte address methods.

  JESD216A describes in the 16th double word how such a chip switches to
  4-Byte addressing. This is used by: entering with 0xb7 (with or without WREN),
  bit 7 of the bank register, and the extended address register map to
  the existing 4BA feature flags, so the regular 4BA handling takes over.

  A method is only used if the table also lists it for leaving 4-Byte
  mode again. Tables without the 16th double word (SFDP before 1.5) are
  still rejected for chips over 16 MiB, as are 4-Byte only chips, which
  need the native 4-Byte opcodes.

  Chips up to 16 MiB are not affected.

* Native 4-Byte instructions are parsed from the 0x84 table for chips larger than 16 MiB

* Native 4-Byte erase instructions are parsed from the 0x84 table for chips larger than 16 MiB.
  The native erasers are added next to the 3-Byte ones, as the flash chip database lists both.

* The page size is parsed from the 11th double word.

* Unit tests covering all the above.

SFDP selects among chips sharing an ID
======================================

Several chip definitions can share one JEDEC ID, for example a newer
revision that kept the ID of the part it replaced. When a probe matches more
than one SPI definition with the same ID, flashrom now reads the SFDP tables
of the chip and compares them with each candidate:

* A definition is ruled out when SFDP contradicts it, for example by a
  different size or by a fingerprint that does not match.
* A definition whose fingerprint matches wins over definitions without one.
* A definition without a fingerprint is selected only when it is the single
  candidate left.

When one definition remains, flashrom uses it and prints which one it selected
among the candidates. Otherwise every matching name is listed as before, and
the chip is chosen with ``-c``.

The fingerprint is the new ``.sfdp`` field of the chip definition. It can say
whether the chip has SFDP at all, the expected SFDP revision, the length of the
basic flash parameter table, and masked values of its double words. See
:doc:`/contrib_howtos/how_to_add_new_chip` for details.

Definitions with a fingerprint: EN25QH32, EN25QH32B, EN25QH64, EN25QH64A,
GD25LD20C/GD25LD20E, GD25LE20C/GD25LE20E/GD25LQ20C/GD25LQ20E, M45PE80,
MT25QU01G, MX25L12805D, N25Q00A..1G, W25Q256JV_Q, W25Q80RV, XM25QH80B.

GitHib mirror
=============

GitHub action is added to build Linux x86-64, macOS Intel and Apple Silicon, and
Windows x86-64 with their supported dependencies. It also runs unit tests on
Linux and MinGW, where GNU linker wrapping is available.

Added support for flashchips
============================

* AT25EU0161A
* AT25EU0041A
* AT25FF041A

* EN25QE32A

* ENE KB9542GF embedded controller (hwversion 0xf0, EDI ID 0x07)

* GD25B128B/GD25Q128B -> wp support added

* IS25LP01GJ
* IS25LP512MG
* IS25WP01GJ
* IS25WP512MG

* MX25LM25645G
* MX77U12851F
* MX77U51255G

* P25D40SH
* PY25Q16HB
* P25Q40HB

* ZB25VQ32E

Special case:

ST M35160
---------

The M35160 is a 16 Kbit (2 kB) SPI EEPROM with incremental registers. Its
package is marked ``160D0WQ``. It has to be used in a different way than most
SPI flash chips:

* No probing / auto-detection. flashrom has no probe function for this
  chip, so it must be selected explicitly on the command line and forced::

      flashrom -p <programmer> -c M35160 --force -r backup.bin

* Read only. The first 32 bytes are incremental registers, which are
  written with their own instruction and only accept increasing values. This
  is not implemented, so flashrom can read the chip but not write or erase it.
  Reading has been verified on real hardware.

* Pinout and supply. The pinout is not the one of the usual 25xx and 95xxx
  SPI memories: pin 1 is ground, 2 chip select, 4 data out, 6 clock, 7 data in
  and 8 the supply. Do not place the chip in a programmer socket that is wired
  for those memories. The chip was tested with a 5 V supply.

Updates to flashchips definitions
=================================

Macro for the common uniform SPI erase layout
---------------------------------------------

``SPI_ERASERS_20_52_D8_60_C7(size)`` is a macro introduced to defined the
very common erase layout of SPI chips: uniform 4 KiB (0x20), 32 KiB (0x52)
and 64 KiB (0xd8) blocks plus both chip erase opcodes (0x60 and 0xC7),
with every block count derived from the chip size.

Macros for supply voltages
--------------------------

Raw millivolt pairs such as ``{2700, 3600}`` could not be searched
without hitting unrelated constants. Named macros keep
the millivolt values and grep only the voltages.

For example, the voltage ``{2700, 3600}`` is now written as ``{MV_2700, MV_3600}``.

Macros for chip sizes
---------------------

``.total_size`` is in KiB, so ``64 * KiB`` read as 64 KiB while it actually meant
64 MiB, and bare values like 32768 were hard to search for.

Macros like ``SIZE_128KiB``/``SIZE_64MiB`` state the size directly and allow grep for chip sizes.

New logo and mascot
===================

flashrom has a mascot now: Rommy The Raven

.. image:: ../logo/flashrom_rommy_256x256.png
  :alt: Rommy
  :align: center

and new logo

.. image:: ../logo/flashrom_runes_with_rommy_500x189.png
  :alt: flashrom logo
  :align: center

Large code refactorings
=======================

Line "This file is part of the flashrom project" removed
--------------------------------------------------------

The line was removed from all files in the tree and no longer needed. SPDX tags are sufficient for each file.

Platform-specific code
----------------------

Large ongoing effort to move all platform-specific code in the /platform directory.

The implementation is split into per-platform files, with the correct file chosen by meson during build time.

This is a change of approach, previously platform-specific code was guarded by pre-processor conditionals,
with all the platforms being in one file.

Misc updates
============

* serial: Refactor to use consistent naming
* doc: Add linux_mtd limitations when toggling WP
* hwaccess_physmap: Improve error handling and documentation
* cli_classic: Replace FIXME with proper error reporting
* 82802ab,jedec: Make shifted address helpers const
* helpers: add a function to parse usb port path
* it87spi: Add timeout to page program operation
* helpers_fileio.h: Extract file I/O declarations to a separate header
* tests/chip.c: Remove fileio from chip tests
* doc: Update how_to_mark_chip_tested
* tests/probe_spi: Refactor repeated code block to prepare mocks
* tests/probe_spi: Add tests for probe_spi_rdid4
* tests/probe_spi: Add tests for probe_spi_big_spansion
* en29lv640b: Clarify write error handling
* github: Update repo-lockdown for longer GitHub tokens
* tests/chip: Move the mock chip for bad status tests to the caller
* dummyflasher: Share the spi_blacklist and spi_ignorelist parser
* dummyflasher: Share the erase opcode emulation
* tests/probe_spi: Add tests for probe_spi_res2
* tree: Remove unused probe_spi_res3
* serial: Turn off inherited flow control on Windows
* tests/probe_spi: Add tests for probe_spi_st95
* dev guide: Reduce time from approve to merge from 3 to 2 days
* Use KiB and MiB macro for sizes
* Use BIT() macro for single-bit masks
* at45db: Print total size in kB as labelled
* probe_spi_at25f: Implement the cache for AT25F_RDID probing
* serprog: Handle failures in parallel bus callbacks
* chipset_enable: Define register macros at file scope
* tests/probe_spi: Add tests for probe_spi_rems
* ch347_spi: Document SPI config packet and validate response
* ch347_spi: Remove mirrored protocol constants from the unit test
* dev guide: List changes exempt from the 2 day merge wait
* probe_spi_res1: Don't sent RDID opcode if the results are in cache
* probe_spi_res1: Don't send RES1 opcode if the results are in cache
* i2c_helper: Rename i2c_helper_linux.c to i2c_helper.c
* flash.h: Stop including windows.h
* meson: Define NOMINMAX on Windows
* platform/serial, print: Drop the min and max undefs
* platform/serial: Pass the serial port handle explicitly
* getopt.h: Fix header guards to match the location of the file
* programmers: Use default_delay() instead of OS sleep functions
* 82802ab: Add timeout and propagate status errors
* tests/probe_spi: Assert that SPI_EDI chips are skipped by default
* tests: Mock the serial port API for programmer tests
* raiden_debug_spi: Batch protocol v2 response IN packets
* flashrom: Skip native 4-Byte erasers on masters without 4-Byte support
* flashrom: Leave 4-Byte address mode when finishing flash access
* sfdp: Rename sfdp_fill_4ba() to sfdp_fill_4ba_feature_flags()
* doc: Add doc how to add new programmer
* buspirate_spi: Free the device name on parameter errors
* Use ERROR_OOM return code and propagate it through
* nv_sma_spi: Fix double free of bus and devnum strings
* cli_classic: Fix double free in forced read path
* platform/udelay: Add missing unistd header for _POSIX_MONOTONIC_CLOCK
* pcidev: Fix memory leak in undo_pci_write
* spidriver: Free the parameters on error paths
* platform/x86_msr: Only build it for the internal programmer on x86
* pcidev: Free the slot parameter on parse errors
* nv_sma_spi: Clean up when the chip select is invalid
* doc: Explain which new programmers are not accepted
* tests: Fix the build with cmocka 2.0.4
* cli_classic: Promote the probe failure and forced read messages to warnings
* flashrom: Fix erase progress total ignoring region offset
