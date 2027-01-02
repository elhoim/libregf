/*
 * Memory allocation functions for testing
 *
 * Copyright (C) 2009-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#if !defined( _REGF_TEST_MEMORY_H )
#define _REGF_TEST_MEMORY_H

#include <common.h>

#if defined( __cplusplus )
extern "C" {
#endif

#if defined( HAVE_MEMORY_TESTS )

/* Memory tests only support aarch64, x86 or x86-64 architectures
 */
#if defined( __aarch64__ ) || defined( __x86__ ) || defined( __x86_64__ )

/* Memory tests cannot be used in combination with DLLs or CygWin
 */
#if !defined( LIBREGF_DLL_IMPORT ) && !defined( __CYGWIN__ )

/* Memory tests require dlsym
 */
#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )

#define HAVE_REGF_TEST_MEMORY	1

#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */
#endif /* !defined( LIBREGF_DLL_IMPORT ) && !defined( __CYGWIN__ ) */
#endif /* defined( __aarch64__ ) || defined( __x86__ ) || defined( __x86_64__ ) */
#endif /* defined( HAVE_MEMORY_TESTS ) */

#if defined( HAVE_REGF_TEST_MEMORY )

extern int regf_test_malloc_attempts_before_fail;

extern int regf_test_memcpy_attempts_before_fail;

extern int regf_test_memset_attempts_before_fail;

extern int regf_test_realloc_attempts_before_fail;

/* Fails every hooked call that the call makes, one at a time, until the call succeeds
 * The hooks have no effect in some environments, e.g. when run with valgrind
 * Checks that every failure is reported and that no object is returned
 */
#define REGF_TEST_ASSERT_EACH_FAILURE( attempts_before_fail, test_number, result, call, object, error ) \
	for( test_number = 0; \
	     test_number < 1024; \
	     test_number++ ) \
	{ \
		attempts_before_fail = test_number; \
		result = call; \
		if( attempts_before_fail != -1 ) \
		{ \
			attempts_before_fail = -1; \
			break; \
		} \
		REGF_TEST_ASSERT_EQUAL_INT( \
		 "result", \
		 result, \
		 -1 ); \
		REGF_TEST_ASSERT_IS_NULL( \
		 "object", \
		 object ); \
		REGF_TEST_ASSERT_IS_NOT_NULL( \
		 "error", \
		 error ); \
		libcerror_error_free( \
		 &error ); \
	} \
	REGF_TEST_ASSERT_EQUAL_INT( \
	 "result", \
	 result, \
	 1 );

/* Makes every hooked call fail, one at a time, until the call makes no more hooked calls
 * The tool either reports the failure or continues without the item that failed
 */
#define REGF_TEST_ASSERT_EACH_INJECTION( attempts_before_fail, test_number, result, call, stream, error ) \
	for( test_number = 0; \
	     test_number < 65536; \
	     test_number++ ) \
	{ \
		rewind( stream ); \
		attempts_before_fail = test_number; \
		result = call; \
		if( attempts_before_fail != -1 ) \
		{ \
			attempts_before_fail = -1; \
			break; \
		} \
		if( result != 1 ) \
		{ \
			REGF_TEST_ASSERT_EQUAL_INT( \
			 "result", \
			 result, \
			 -1 ); \
			REGF_TEST_ASSERT_IS_NOT_NULL( \
			 "error", \
			 error ); \
		} \
		libcerror_error_free( \
		 &error ); \
	} \
	REGF_TEST_ASSERT_EQUAL_INT( \
	 "result", \
	 result, \
	 1 );

#endif /* defined( HAVE_REGF_TEST_MEMORY ) */

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _REGF_TEST_MEMORY_H ) */

