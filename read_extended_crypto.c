/*
 * SPDX-License-Identifier: GPL-2.0-or-later
 * SPDX-FileCopyrightText: 2026 Abdelkader Boudih <coreboot@seuros.com>
 */

#include <openssl/evp.h>
#include <openssl/sha.h>
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>

#include "log.h"
#include "flash.h"
#include "libflashrom.h"
#include "read_extended.h"

/* Read flash, compute SHA256, and optionally verify against an expected hex string.
 * If expected_hex is NULL, the digest is printed. Otherwise it is compared and
 * a non-zero value is returned on mismatch. */
int read_extended_sha256(struct flashctx *const flash, const char *expected_hex)
{
	const size_t size = flashrom_flash_getsize(flash);
	unsigned char *buf = calloc(size, 1);
	int ret = 0;

	if (!buf) {
		msg_gerr("Memory allocation failed!\n");
		return 1;
	}

	ret = flashrom_image_read(flash, buf, size);
	if (ret)
		goto free_out;

	unsigned char digest[SHA256_DIGEST_LENGTH];
	size_t digest_len = sizeof(digest);
	if (!EVP_Q_digest(NULL, "SHA256", NULL, buf, size, digest, &digest_len)) {
		msg_gerr("SHA256 computation failed!\n");
		ret = 1;
		goto free_out;
	}

	char hex[SHA256_DIGEST_LENGTH * 2 + 1];
	for (int i = 0; i < SHA256_DIGEST_LENGTH; i++)
		snprintf(hex + i * 2, 3, "%02x", digest[i]);

	if (!expected_hex) {
		msg_ginfo("SHA256: %s\n", hex);
	} else if (strcasecmp(hex, expected_hex) == 0) {
		msg_ginfo("SHA256: %s  OK\n", hex);
	} else {
		msg_gerr("SHA256 mismatch!\n  expected: %s\n  got:      %s\n",
			 expected_hex, hex);
		ret = 1;
	}

free_out:
	free(buf);
	return ret;
}
