/*
 * SPDX-License-Identifier: GPL-2.0-only
 * SPDX-FileCopyrightText: 2021 Google LLC
 */

/*
 * This header is included in all files when they are built for unit test
 * environment, for all the files to be covered by dynamic memory allocation
 * checks (checks for memory leaks, buffer overflows and underflows).
 *
 * See flashrom_test_dep in meson.build for more details.
 *
 * https://api.cmocka.org/group__cmocka__alloc.html
 */

/*
 * The cmocka allocation functions are not declared here, because the type of
 * their line argument depends on the cmocka version. These functions forward
 * to them from tests.c, which gets the prototypes from cmocka.h.
 */
void *unittest_malloc(size_t size, const char *file, int line);
void *unittest_realloc(void *ptr, size_t size, const char *file, int line);
void *unittest_calloc(size_t number_of_elements, size_t size, const char *file, int line);
void unittest_free(void *ptr, const char *file, int line);

#ifdef malloc
#undef malloc
#endif
#ifdef calloc
#undef calloc
#endif
#ifdef realloc
#undef realloc
#endif
#ifdef free
#undef free
#endif

#define malloc(size) unittest_malloc(size, __FILE__, __LINE__)
#define realloc(ptr, size) unittest_realloc(ptr, size, __FILE__, __LINE__)
#define calloc(num, size) unittest_calloc(num, size, __FILE__, __LINE__)
#define free(ptr) unittest_free(ptr, __FILE__, __LINE__)
