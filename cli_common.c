/*
 * SPDX-License-Identifier: GPL-2.0-or-later
 * SPDX-FileCopyrightText: 2009 Uwe Hermann <uwe@hermann-uwe.de>
 * SPDX-FileCopyrightText: 2009 Carl-Daniel Hailfinger
 * SPDX-FileCopyrightText: 2011-2014 Stefan Tauner
 */

#include "platform/string.h"
#include "flash.h"
#include "log.h"
#include <stdlib.h>

static void print_ops_with_test_state(const struct flashchip *chip, enum test_state chip_test_state,
				      const char *test_state_label)
{
	const struct {
		enum test_state state;
		const char *name;
	} ops[] = {
		{ chip->tested.probe, " PROBE" },
		{ chip->tested.read, " READ" },
		{ chip->tested.erase, " ERASE" },
		{ chip->tested.write, " WRITE" },
		{ chip->tested.wp, " WP" },
	};
	bool match_found = false;

	for (size_t i = 0; i < ARRAY_SIZE(ops); i++) {
		if (ops[i].state != chip_test_state)
			continue;
		if (!match_found)
			msg_cinfo("This flash part has status %s for operations:", test_state_label);
		match_found = true;
		msg_cinfo("%s", ops[i].name);
	}
	if (match_found)
		msg_cinfo("\n");
}

void print_chip_support_status(const struct flashchip *chip)
{
	if (chip->feature_bits & FEATURE_OTP) {
		msg_cdbg("This chip may contain one-time programmable memory. flashrom cannot read\n"
			 "and may never be able to write it, hence it may not be able to completely\n"
			 "clone the contents of this chip (see man page for details).\n");
	}

	if ((chip->tested.erase == NA) && (chip->tested.write == NA)) {
		msg_cdbg("This chip's main memory can not be erased/written by design.\n");
	}

	if ((chip->tested.probe == BAD) || (chip->tested.probe == NT) ||
	    (chip->tested.read == BAD)  || (chip->tested.read == NT) ||
	    (chip->tested.erase == BAD) || (chip->tested.erase == NT) ||
	    (chip->tested.write == BAD) || (chip->tested.write == NT) ||
	    (chip->tested.wp == BAD) || (chip->tested.wp == NT)){
		msg_cinfo("===\n");
		print_ops_with_test_state(chip, BAD, "NOT WORKING");
		print_ops_with_test_state(chip, NT, "UNTESTED");
		msg_cinfo("The test status of this chip may have been updated in the latest development\n"
			  "version of flashrom. If you are running the latest development version,\n"
			  "please email a report to flashrom@flashrom.org if any of the above operations\n"
			  "work correctly for you with this flash chip. Please include the flashrom log\n"
			  "file for all operations you tested (see the man page for details), and mention\n"
			  "which mainboard or programmer you tested in the subject line.\n"
			  "You can also try to follow the instructions here:\n"
			  "https://www.flashrom.org/contrib_howtos/how_to_mark_chip_tested.html\n"
			  "Thanks for your help!\n");
	}
}
