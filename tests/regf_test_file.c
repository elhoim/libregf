/*
 * Library file type test program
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

#include <common.h>
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "regf_test_data.h"
#include "regf_test_functions.h"
#include "regf_test_function_hooks.h"
#include "regf_test_getopt.h"
#include "regf_test_libbfio.h"
#include "regf_test_libcerror.h"
#include "regf_test_libregf.h"
#include "regf_test_macros.h"
#include "regf_test_memory.h"
#include "regf_test_unused.h"

#include "../libregf/libregf_file.h"

#if !defined( LIBREGF_HAVE_BFIO )

LIBREGF_EXTERN \
int libregf_check_file_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBREGF_EXTERN \
int libregf_file_open_file_io_handle(
     libregf_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libregf_error_t **error );

#endif /* !defined( LIBREGF_HAVE_BFIO ) */

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make regf_test_file generate verbose output
#define REGF_TEST_FILE_VERBOSE
 */

/* Creates and opens a source file
 * Returns 1 if successful or -1 on error
 */
int regf_test_file_open_source(
     libregf_file_t **file,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "regf_test_file_open_source";
	int result            = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libregf_file_initialize(
	     file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize file.",
		 function );

		goto on_error;
	}
	result = libregf_file_open_file_io_handle(
	          *file,
	          file_io_handle,
	          LIBREGF_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *file != NULL )
	{
		libregf_file_free(
		 file,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source file
 * Returns 1 if successful or -1 on error
 */
int regf_test_file_close_source(
     libregf_file_t **file,
     libcerror_error_t **error )
{
	static char *function = "regf_test_file_close_source";
	int result            = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
		 function );

		return( -1 );
	}
	if( libregf_file_close(
	     *file,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close file.",
		 function );

		result = -1;
	}
	if( libregf_file_free(
	     file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free file.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libregf_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libregf_file_t *file            = NULL;
	int result                      = 0;

#if defined( HAVE_REGF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libregf_file_initialize(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libregf_file_free(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libregf_file_initialize(
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	file = (libregf_file_t *) 0x12345678UL;

	result = libregf_file_initialize(
	          &file,
	          &error );

	file = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_REGF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libregf_file_initialize with malloc failing
		 */
		regf_test_malloc_attempts_before_fail = test_number;

		result = libregf_file_initialize(
		          &file,
		          &error );

		if( regf_test_malloc_attempts_before_fail != -1 )
		{
			regf_test_malloc_attempts_before_fail = -1;

			if( file != NULL )
			{
				libregf_file_free(
				 &file,
				 NULL );
			}
		}
		else
		{
			REGF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			REGF_TEST_ASSERT_IS_NULL(
			 "file",
			 file );

			REGF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libregf_file_initialize with memset failing
		 */
		regf_test_memset_attempts_before_fail = test_number;

		result = libregf_file_initialize(
		          &file,
		          &error );

		if( regf_test_memset_attempts_before_fail != -1 )
		{
			regf_test_memset_attempts_before_fail = -1;

			if( file != NULL )
			{
				libregf_file_free(
				 &file,
				 NULL );
			}
		}
		else
		{
			REGF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			REGF_TEST_ASSERT_IS_NULL(
			 "file",
			 file );

			REGF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_REGF_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libregf_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libregf_file_free function
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libregf_file_free(
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libregf_file_open function
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	libregf_file_t *file     = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = regf_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libregf_file_initialize(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libregf_file_open(
	          file,
	          narrow_source,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libregf_file_open(
	          NULL,
	          narrow_source,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_file_open(
	          file,
	          NULL,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_file_open(
	          file,
	          narrow_source,
	          -1,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libregf_file_open(
	          file,
	          narrow_source,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libregf_file_free(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libregf_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libregf_file_open_wide function
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	libregf_file_t *file     = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = regf_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libregf_file_initialize(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libregf_file_open_wide(
	          file,
	          wide_source,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libregf_file_open_wide(
	          NULL,
	          wide_source,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_file_open_wide(
	          file,
	          NULL,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_file_open_wide(
	          file,
	          wide_source,
	          -1,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libregf_file_open_wide(
	          file,
	          wide_source,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libregf_file_free(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libregf_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libregf_file_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_open_file_io_handle(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libregf_file_t *file             = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

        REGF_TEST_ASSERT_IS_NOT_NULL(
         "file_io_handle",
         file_io_handle );

        REGF_TEST_ASSERT_IS_NULL(
         "error",
         error );

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

        REGF_TEST_ASSERT_IS_NULL(
         "error",
         error );

	result = libregf_file_initialize(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libregf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libregf_file_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_file_open_file_io_handle(
	          file,
	          NULL,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          -1,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libregf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libregf_file_free(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
         "file_io_handle",
         file_io_handle );

        REGF_TEST_ASSERT_IS_NULL(
         "error",
         error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libregf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libregf_file_close function
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libregf_file_close(
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libregf_file_open and libregf_file_close functions
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error = NULL;
	libregf_file_t *file     = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libregf_file_initialize(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libregf_file_open_wide(
	          file,
	          source,
	          LIBREGF_OPEN_READ,
	          &error );
#else
	result = libregf_file_open(
	          file,
	          source,
	          LIBREGF_OPEN_READ,
	          &error );
#endif

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libregf_file_close(
	          file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libregf_file_open_wide(
	          file,
	          source,
	          LIBREGF_OPEN_READ,
	          &error );
#else
	result = libregf_file_open(
	          file,
	          source,
	          LIBREGF_OPEN_READ,
	          &error );
#endif

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libregf_file_close(
	          file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libregf_file_free(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libregf_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libregf_file_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_signal_abort(
     libregf_file_t *file )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libregf_file_signal_abort(
	          file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libregf_file_signal_abort(
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libregf_file_is_corrupted function
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_is_corrupted(
     libregf_file_t *file )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libregf_file_is_corrupted(
	          file,
	          &error );

	REGF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libregf_file_is_corrupted(
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libregf_file_get_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_get_ascii_codepage(
     libregf_file_t *file )
{
	libcerror_error_t *error  = NULL;
	int ascii_codepage        = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = libregf_file_get_ascii_codepage(
	          file,
	          &ascii_codepage,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libregf_file_get_ascii_codepage(
	          NULL,
	          &ascii_codepage,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_file_get_ascii_codepage(
	          file,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libregf_file_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_set_ascii_codepage(
     libregf_file_t *file )
{
	int supported_codepages[ 15 ] = {
		LIBREGF_CODEPAGE_ASCII,
		LIBREGF_CODEPAGE_WINDOWS_874,
		LIBREGF_CODEPAGE_WINDOWS_932,
		LIBREGF_CODEPAGE_WINDOWS_936,
		LIBREGF_CODEPAGE_WINDOWS_949,
		LIBREGF_CODEPAGE_WINDOWS_950,
		LIBREGF_CODEPAGE_WINDOWS_1250,
		LIBREGF_CODEPAGE_WINDOWS_1251,
		LIBREGF_CODEPAGE_WINDOWS_1252,
		LIBREGF_CODEPAGE_WINDOWS_1253,
		LIBREGF_CODEPAGE_WINDOWS_1254,
		LIBREGF_CODEPAGE_WINDOWS_1255,
		LIBREGF_CODEPAGE_WINDOWS_1256,
		LIBREGF_CODEPAGE_WINDOWS_1257,
		LIBREGF_CODEPAGE_WINDOWS_1258 };

	int unsupported_codepages[ 17 ] = {
		LIBREGF_CODEPAGE_ISO_8859_1,
		LIBREGF_CODEPAGE_ISO_8859_2,
		LIBREGF_CODEPAGE_ISO_8859_3,
		LIBREGF_CODEPAGE_ISO_8859_4,
		LIBREGF_CODEPAGE_ISO_8859_5,
		LIBREGF_CODEPAGE_ISO_8859_6,
		LIBREGF_CODEPAGE_ISO_8859_7,
		LIBREGF_CODEPAGE_ISO_8859_8,
		LIBREGF_CODEPAGE_ISO_8859_9,
		LIBREGF_CODEPAGE_ISO_8859_10,
		LIBREGF_CODEPAGE_ISO_8859_11,
		LIBREGF_CODEPAGE_ISO_8859_13,
		LIBREGF_CODEPAGE_ISO_8859_14,
		LIBREGF_CODEPAGE_ISO_8859_15,
		LIBREGF_CODEPAGE_ISO_8859_16,
		LIBREGF_CODEPAGE_KOI8_R,
		LIBREGF_CODEPAGE_KOI8_U };

	libcerror_error_t *error = NULL;
	int codepage             = 0;
	int index                = 0;
	int result               = 0;

	/* Test set ASCII codepage
	 */
	for( index = 0;
	     index < 15;
	     index++ )
	{
		codepage = supported_codepages[ index ];

		result = libregf_file_set_ascii_codepage(
		          file,
		          codepage,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		REGF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libregf_file_set_ascii_codepage(
	          NULL,
	          LIBREGF_CODEPAGE_ASCII,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	for( index = 0;
	     index < 17;
	     index++ )
	{
		codepage = unsupported_codepages[ index ];

		result = libregf_file_set_ascii_codepage(
		          file,
		          codepage,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		REGF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Clean up
	 */
	result = libregf_file_set_ascii_codepage(
	          file,
	          LIBREGF_CODEPAGE_WINDOWS_1252,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libregf_file_get_format_version function
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_get_format_version(
     libregf_file_t *file )
{
	libcerror_error_t *error = NULL;
	uint32_t major_version   = 0;
	uint32_t minor_version   = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libregf_file_get_format_version(
	          file,
	          &major_version,
	          &minor_version,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libregf_file_get_format_version(
	          NULL,
	          &major_version,
	          &minor_version,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_file_get_format_version(
	          file,
	          NULL,
	          &minor_version,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_file_get_format_version(
	          file,
	          &major_version,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libregf_file_get_type function
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_get_type(
     libregf_file_t *file )
{
	libcerror_error_t *error = NULL;
	uint32_t type            = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libregf_file_get_type(
	          file,
	          &type,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libregf_file_get_type(
	          NULL,
	          &type,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_file_get_type(
	          file,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libregf_file_get_root_key function
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_get_root_key(
     libregf_file_t *file )
{
	libcerror_error_t *error = NULL;
	libregf_key_t *root_key  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libregf_file_get_root_key(
	          file,
	          &root_key,
	          &error );

	REGF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( result != 0 )
	{
		REGF_TEST_ASSERT_IS_NOT_NULL(
		 "root_key",
		 root_key );

		result = libregf_key_free(
		          &root_key,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		REGF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libregf_file_get_root_key(
	          NULL,
	          &root_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "root_key",
	 root_key );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_file_get_root_key(
	          file,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "root_key",
	 root_key );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libregf_file_get_key_by_utf8_path function
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_get_key_by_utf8_path(
     libregf_file_t *file )
{
	uint8_t utf8_key_path[ 7 ] = { 'S', 'e', 'l', 'e', 'c', 't', 0 };
	libcerror_error_t *error   = NULL;
	libregf_key_t *key         = 0;
	int result                 = 0;

	/* Test regular cases
	 */
	result = libregf_file_get_key_by_utf8_path(
	          file,
	          utf8_key_path,
	          6,
	          &key,
	          &error );

	REGF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( result != 0 )
	{
		REGF_TEST_ASSERT_IS_NOT_NULL(
		 "key",
		 key );

		result = libregf_key_free(
		          &key,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		REGF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libregf_file_get_key_by_utf8_path(
	          NULL,
	          utf8_key_path,
	          6,
	          &key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "key",
	 key );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_file_get_key_by_utf8_path(
	          file,
	          NULL,
	          6,
	          &key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "key",
	 key );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_file_get_key_by_utf8_path(
	          file,
	          utf8_key_path,
	          (size_t) SSIZE_MAX + 1,
	          &key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "key",
	 key );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_file_get_key_by_utf8_path(
	          file,
	          utf8_key_path,
	          6,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "key",
	 key );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libregf_file_get_key_by_utf16_path function
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_get_key_by_utf16_path(
     libregf_file_t *file )
{
	uint16_t utf16_key_path[ 7 ] = { 'S', 'e', 'l', 'e', 'c', 't', 0 };
	libcerror_error_t *error     = NULL;
	libregf_key_t *key           = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = libregf_file_get_key_by_utf16_path(
	          file,
	          utf16_key_path,
	          6,
	          &key,
	          &error );

	REGF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( result != 0 )
	{
		REGF_TEST_ASSERT_IS_NOT_NULL(
		 "key",
		 key );

		result = libregf_key_free(
		          &key,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		REGF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libregf_file_get_key_by_utf16_path(
	          NULL,
	          utf16_key_path,
	          6,
	          &key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "key",
	 key );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_file_get_key_by_utf16_path(
	          file,
	          NULL,
	          6,
	          &key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "key",
	 key );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_file_get_key_by_utf16_path(
	          file,
	          utf16_key_path,
	          (size_t) SSIZE_MAX + 1,
	          &key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "key",
	 key );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_file_get_key_by_utf16_path(
	          file,
	          utf16_key_path,
	          6,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "key",
	 key );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests opening a synthetic transaction log file (dirty vector path)
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_open_transaction_log(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libregf_file_t *file             = NULL;
	uint8_t *log_data                = NULL;
	size_t log_data_size             = 0;
	uint32_t file_type               = 0;
	int result                       = 0;

	log_data = regf_test_data_generate_transaction_log(
	            &log_data_size );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "log_data",
	 log_data );

	result = regf_test_open_file_io_handle(
	          &file_io_handle,
	          log_data,
	          log_data_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_initialize(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_get_type(
	          file,
	          &file_type,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_UINT32(
	 "file_type",
	 file_type,
	 (uint32_t) LIBREGF_FILE_TYPE_TRANSACTION_LOG1 );

	result = libregf_file_close(
	          file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libregf_file_free(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = regf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 log_data );

	log_data = NULL;

	/* Test error cases: bad header, bad dirty vector, bad hive bin, closed file getters
	 */
	log_data = regf_test_data_generate_transaction_log(
	            &log_data_size );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "log_data",
	 log_data );

	log_data[ 512 ] = 'X';

	result = regf_test_open_file_io_handle(
	          &file_io_handle,
	          log_data,
	          log_data_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_initialize(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test invalid access flags on open_file_io_handle
	 */
	result = libregf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBREGF_OPEN_WRITE,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          0,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test getters on unopened file (missing file_header / hive_bins_list)
	 */
	result = libregf_file_get_format_version(
	          file,
	          &file_type,
	          &file_type,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_file_get_type(
	          file,
	          &file_type,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_file_free(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = regf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 log_data );

	log_data = NULL;

	/* Test opening a file with invalid header signature
	 */
	log_data = regf_test_data_generate_hive(
	            &log_data_size );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "log_data",
	 log_data );

	log_data[ 0 ] = 'X';

	result = regf_test_open_file_io_handle(
	          &file_io_handle,
	          log_data,
	          log_data_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_initialize(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Fix header, corrupt hive bin signature -> opens as corrupted
	 */
	log_data[ 0 ]    = 'r';
	log_data[ 4096 ] = 'X';

	result = libregf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libregf_file_is_corrupted(
	          file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_close(
	          file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libregf_file_free(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = regf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 log_data );

	log_data = NULL;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libregf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( log_data != NULL )
	{
		memory_free(
		 log_data );
	}
	return( 0 );
}

/* Tests opening and reading a synthetic hive in format version 1.1
 * In this version the cells contain 4 additional bytes before the record or value data
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_format_version_1_1(
     void )
{
	uint32_t cell_offsets[ 38 ] = {
		0x0020, 0x0080, 0x00a0, 0x0100, 0x0200, 0x0300, 0x0380, 0x0400,
		0x0440, 0x0480, 0x04c0, 0x0500, 0x0540, 0x0580, 0x05c0, 0x0600,
		0x0640, 0x0700, 0x0740, 0x0760, 0x0780, 0x0800, 0x0880, 0x08c0,
		0x0900, 0x0940, 0x0980, 0x09c0, 0x0a00, 0x0a40, 0x0a80, 0x0b00,
		0x0b20, 0x0b60, 0x0ba0, 0x0be0, 0x0c20, 0x0c40 };

	uint8_t data[ 128 ];
	uint8_t utf8_string[ 32 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libregf_file_t *file             = NULL;
	libregf_key_t *key               = NULL;
	libregf_key_t *sub_key           = NULL;
	libregf_value_t *value           = NULL;
	uint8_t *cell_data               = NULL;
	uint8_t *hive_data               = NULL;
	size_t byte_index                = 0;
	size_t hive_data_size            = 0;
	size_t size                      = 0;
	uint32_t cell_size               = 0;
	uint32_t major_version           = 0;
	uint32_t minor_version           = 0;
	int number_of_elements           = 0;
	int offset_index                 = 0;
	int result                       = 0;

	hive_data = regf_test_data_generate_hive(
	             &hive_data_size );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "hive_data",
	 hive_data );

	/* Change the minor format version from 5 to 1 and update the XOR-32 checksum
	 */
	hive_data[ 24 ]  = 1;
	hive_data[ 508 ] ^= 5 ^ 1;

	/* Move the data of the cells 4 bytes towards the end of the cell
	 */
	for( offset_index = 0;
	     offset_index < 38;
	     offset_index++ )
	{
		cell_data = &( hive_data[ 4096 + cell_offsets[ offset_index ] ] );

		byte_stream_copy_to_uint32_little_endian(
		 cell_data,
		 cell_size );

		cell_size = (uint32_t) ( -(int32_t) cell_size );

		for( byte_index = cell_size - 1;
		     byte_index >= 8;
		     byte_index-- )
		{
			cell_data[ byte_index ] = cell_data[ byte_index - 4 ];
		}
		for( byte_index = 4;
		     byte_index < 8;
		     byte_index++ )
		{
			cell_data[ byte_index ] = 0;
		}
	}
	result = regf_test_open_file_io_handle(
	          &file_io_handle,
	          hive_data,
	          hive_data_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_initialize(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_get_format_version(
	          file,
	          &major_version,
	          &minor_version,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_UINT32(
	 "major_version",
	 major_version,
	 (uint32_t) 1 );

	REGF_TEST_ASSERT_EQUAL_UINT32(
	 "minor_version",
	 minor_version,
	 (uint32_t) 1 );

	result = libregf_file_get_root_key(
	          file,
	          &key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_is_corrupted(
	          key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libregf_key_get_number_of_sub_keys(
	          key,
	          &number_of_elements,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_keys",
	 number_of_elements,
	 2 );

	result = libregf_key_get_number_of_values(
	          key,
	          &number_of_elements,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "number_of_values",
	 number_of_elements,
	 10 );

	result = libregf_key_get_security_descriptor_size(
	          key,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 20 );

	result = libregf_key_get_security_descriptor(
	          key,
	          data,
	          128,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "data[ 0 ]",
	 data[ 0 ],
	 1 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "data[ 3 ]",
	 data[ 3 ],
	 0x80 );

	result = libregf_key_get_value_by_utf8_name(
	          key,
	          (uint8_t *) "StrVal",
	          6,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_value_utf8_string(
	          value,
	          utf8_string,
	          32,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf8_string,
	          "Hello",
	          6 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libregf_value_free(
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_sub_key_by_utf8_path(
	          key,
	          (uint8_t *) "Software\\Child",
	          14,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_number_of_values(
	          sub_key,
	          &number_of_elements,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "number_of_values",
	 number_of_elements,
	 4 );

	result = libregf_key_get_value_by_utf8_name(
	          sub_key,
	          (uint8_t *) "ResList",
	          7,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_value_data(
	          value,
	          data,
	          4,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "data[ 0 ]",
	 data[ 0 ],
	 4 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "data[ 3 ]",
	 data[ 3 ],
	 1 );

	result = libregf_value_free(
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_free(
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_sub_key_by_utf8_path(
	          key,
	          (uint8_t *) "System\\LeafKey",
	          14,
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_free(
	          &sub_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_free(
	          &key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_free(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = regf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 hive_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( value != NULL )
	{
		libregf_value_free(
		 &value,
		 NULL );
	}
	if( sub_key != NULL )
	{
		libregf_key_free(
		 &sub_key,
		 NULL );
	}
	if( key != NULL )
	{
		libregf_key_free(
		 &key,
		 NULL );
	}
	if( file != NULL )
	{
		libregf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( hive_data != NULL )
	{
		memory_free(
		 hive_data );
	}
	return( 0 );
}

/* Damaged synthetic hive data and the expected results
 */
typedef struct regf_test_file_damaged_data_values regf_test_file_damaged_data_values_t;

struct regf_test_file_damaged_data_values
{
	/* The offset relative to the start of the hive bins
	 */
	size_t offset;

	/* The little-endian value written at the offset and its size
	 */
	uint32_t value;
	int value_size;

	const char *key_path;
	const char *value_name;

	int open_result;
	int file_is_corrupted;
	int key_result;
	int key_is_corrupted;
	int number_of_values;
	int number_of_sub_keys;
	int value_result;
	int value_is_corrupted;

	/* The value data size or -1 if it cannot be retrieved
	 */
	int value_data_size;
};

regf_test_file_damaged_data_values_t regf_test_file_damaged_data_values[] = {
	/* Root key class name size exceeds the class name cell
	 */
	{ 0x6e, 0x00000200UL, 2, NULL, NULL, 1, 0, -1, 0, 0, 0, -2, 0, -1 },
	/* Root key class name offset of 0 with a class name size
	 */
	{ 0x54, 0x00000000UL, 4, NULL, NULL, 1, 0, -1, 0, 0, 0, -2, 0, -1 },
	/* Root key class name offset outside the hive bins
	 */
	{ 0x54, 0x00100000UL, 4, NULL, NULL, 1, 0, -1, 0, 0, 0, -2, 0, -1 },
	/* Root key security key offset outside the hive bins
	 */
	{ 0x50, 0x00100000UL, 4, NULL, NULL, 1, 0, -1, 0, 0, 0, -2, 0, -1 },
	/* Root key security key offset refers to a value list
	 */
	{ 0x50, 0x00000100UL, 4, NULL, NULL, 1, 0, -1, 0, 0, 0, -2, 0, -1 },
	/* Security descriptor size exceeds the security key cell
	 */
	{ 0x214, 0x00001000UL, 4, NULL, NULL, 1, 0, -1, 0, 0, 0, -2, 0, -1 },
	/* Root key values list offset of 0
	 */
	{ 0x4c, 0x00000000UL, 4, NULL, "StrVal", 1, 0, -1, 0, 0, 0, -2, 0, -1 },
	/* Root key values list offset outside the hive bins
	 */
	{ 0x4c, 0x00100000UL, 4, NULL, "StrVal", 1, 0, 1, 1, 0, 2, 0, 0, -1 },
	/* Root key number of values exceeds the values list cell
	 */
	{ 0x48, 0x00010000UL, 4, NULL, "StrVal", 1, 0, -1, 0, 0, 0, -2, 0, -1 },
	/* Values list entry outside the hive bins
	 */
	{ 0x108, 0x00100000UL, 4, NULL, "StrVal", 1, 0, 1, 1, 9, 2, 0, 0, -1 },
	/* Values list entry of 0
	 */
	{ 0x108, 0x00000000UL, 4, NULL, "StrVal", 1, 0, 1, 0, 10, 2, -1, 0, -1 },
	/* Values list entry refers to data instead of a value key
	 */
	{ 0x108, 0x00000a00UL, 4, NULL, "StrVal", 1, 0, 1, 0, 10, 2, 0, 0, -1 },
	/* Value data offset outside the hive bins
	 */
	{ 0x44c, 0x00100000UL, 4, NULL, "StrVal", 1, 0, 1, 0, 10, 2, 1, 1, 0 },
	/* Value data size exceeds the data cell
	 */
	{ 0x448, 0x00001000UL, 4, NULL, "StrVal", 1, 0, 1, 0, 10, 2, 1, 1, 12 },
	/* Binary value data size exceeds the data cell, the data is truncated to the cell
	 */
	{ 0x04c8, 0x00001000UL, 4, NULL, "BinVal", 1, 0, 1, 0, 10, 2, 1, 1, 60 },
	/* String value data size larger than the string
	 */
	{ 0x448, 0x00000020UL, 4, NULL, "StrVal", 1, 0, 1, 0, 10, 2, 1, 0, 12 },
	/* String value data size smaller than the string
	 */
	{ 0x448, 0x00000006UL, 4, NULL, "StrVal", 1, 0, 1, 0, 10, 2, 1, 0, 6 },
	/* Data stored in the value key with a size of 8
	 */
	{ 0x508, 0x80000008UL, 4, NULL, "DwordLE", 1, 0, 1, 0, 10, 2, -1, 0, -1 },
	/* String stored in the value key with a size of 1
	 */
	{ 0x448, 0x80000001UL, 4, NULL, "StrVal", 1, 0, 1, 0, 10, 2, 1, 0, 2 },
	/* Value name size exceeds the value key cell
	 */
	{ 0x446, 0x0000ffffUL, 2, NULL, "StrVal", 1, 0, 1, 0, 10, 2, -1, 0, -1 },
	/* Sub keys list offset of 0
	 */
	{ 0x40, 0x00000000UL, 4, "System", NULL, 1, 0, -1, 0, 0, 0, -2, 0, -1 },
	/* Sub keys list offset of -1
	 */
	{ 0x40, 0xffffffffUL, 4, "System", NULL, 1, 0, -1, 0, 0, 0, -2, 0, -1 },
	/* Sub keys list offset outside the hive bins
	 */
	{ 0x40, 0x00100000UL, 4, "System", NULL, 1, 0, -1, 0, 0, 0, -2, 0, -1 },
	/* Sub keys list offset refers to a values list
	 */
	{ 0x40, 0x00000100UL, 4, "System", NULL, 1, 0, -1, 0, 0, 0, -2, 0, -1 },
	/* Index root element outside the hive bins
	 */
	{ 0x88, 0x00100000UL, 4, "System", NULL, 1, 0, 0, 0, 0, 0, -2, 0, -1 },
	/* Index root element refers to itself
	 */
	{ 0x88, 0x00000080UL, 4, "System", NULL, 1, 0, -1, 0, 0, 0, -2, 0, -1 },
	/* Hash leaf number of elements exceeds the cell
	 */
	{ 0xa6, 0x0000ffffUL, 2, "System", NULL, 1, 0, -1, 0, 0, 0, -2, 0, -1 },
	/* Hash leaf element outside the hive bins
	 */
	{ 0xa8, 0x00100000UL, 4, "System", NULL, 1, 0, 1, 1, 0, 1, -2, 0, -1 },
	/* Hash leaf element refers to a values list
	 */
	{ 0xa8, 0x00000100UL, 4, "System", NULL, 1, 0, -1, 0, 0, 0, -2, 0, -1 },
	/* Second hive bin has an unexpected offset
	 */
	{ 0x1004, 0x00002000UL, 4, NULL, NULL, -1, 0, -2, 0, 0, 0, -2, 0, -1 },
	/* Second hive bin has no signature
	 */
	{ 0x1000, 0x00000000UL, 4, NULL, NULL, 1, 1, 1, 0, 10, 2, -2, 0, -1 },
	/* Second hive bin size smaller than its cells
	 */
	{ 0x1008, 0x00004000UL, 4, NULL, NULL, 1, 1, 1, 0, 10, 2, -2, 0, -1 },
	/* Cell size of 0x80000000
	 */
	{ 0x20, 0x80000000UL, 4, NULL, NULL, 1, 0, -1, 0, 0, 0, -2, 0, -1 },
	/* Cell size smaller than 4
	 */
	{ 0x20, 0xfffffffeUL, 4, NULL, NULL, 1, 0, -1, 0, 0, 0, -2, 0, -1 },
	/* Cell size not a multiple of 8
	 */
	{ 0x20, 0xfffffff4UL, 4, NULL, NULL, 1, 0, -1, 0, 0, 0, -2, 0, -1 },
	/* Cell size exceeds the hive bin
	 */
	{ 0x20, 0xfff00000UL, 4, NULL, NULL, 1, 0, -1, 0, 0, 0, -2, 0, -1 },
	/* Data block key with too many segments
	 */
	{ 0x1026, 0x0000ffffUL, 2, "Software", "BigData", 1, 0, 1, 0, 2, 1, -1, 0, -1 },
	/* Data block key with 1 segment more than fits in the data block list cell
	 */
	{ 0x1026, 0x00000006UL, 2, "Software", "BigData", 1, 0, 1, 0, 2, 1, -1, 0, -1 },
	/* Data block key without segments
	 */
	{ 0x1026, 0x00000000UL, 2, "Software", "BigData", 1, 0, 1, 0, 2, 1, 1, 0, 0 },
	/* Data block key with 1 segment
	 */
	{ 0x1026, 0x00000001UL, 2, "Software", "BigData", 1, 0, 1, 0, 2, 1, 1, 0, 16344 },
	/* Data block list offset outside the hive bins
	 */
	{ 0x1028, 0x00100000UL, 4, "Software", "BigData", 1, 0, 1, 0, 2, 1, 1, 1, 0 },
	/* First data block segment outside the hive bins
	 */
	{ 0x103c, 0x00100000UL, 4, "Software", "BigData", 1, 0, 1, 0, 2, 1, 1, 1, -1 },
	/* Second data block segment outside the hive bins
	 */
	{ 0x1040, 0x00100000UL, 4, "Software", "BigData", 1, 0, 1, 0, 2, 1, 1, 1, -1 },
	/* Data block key without signature
	 */
	{ 0x1024, 0x00000000UL, 2, "Software", "BigData", 1, 0, 1, 0, 2, 1, -1, 0, -1 },
	/* Value data size smaller than the data blocks
	 */
	{ 0x888, 0x00003fdcUL, 4, "Software", "BigData", 1, 0, 1, 0, 2, 1, 1, 0, 16348 },
	/* Data block list offset refers to the middle of a cell
	 */
	{ 0x1028, 0x0000103cUL, 4, "Software", "BigData", 1, 0, 1, 0, 2, 1, 1, 1, 0 },
	/* Data block segment offset refers to the middle of a cell
	 */
	{ 0x103c, 0x00001054UL, 4, "Software", "BigData", 1, 0, 1, 0, 2, 1, 1, 1, -1 },
	/* Value data offset of a data block key outside the hive bins
	 */
	{ 0x88c, 0x00100000UL, 4, "Software", "BigData", 1, 0, 1, 0, 2, 1, 1, 1, 0 } };

/* Tests opening and reading damaged synthetic hive data
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_damaged_data(
     void )
{
	libbfio_handle_t *file_io_handle                     = NULL;
	libcerror_error_t *error                             = NULL;
	libregf_file_t *file                                 = NULL;
	libregf_key_t *key                                   = NULL;
	libregf_value_t *value                               = NULL;
	regf_test_file_damaged_data_values_t *damaged_values = NULL;
	uint8_t *hive_data                                   = NULL;
	size_t byte_index                                    = 0;
	size_t hive_data_size                                = 0;
	size_t value_data_size                               = 0;
	int number_of_elements                               = 0;
	int number_of_test_values                            = 0;
	int result                                           = 0;
	int test_number                                      = 0;

	number_of_test_values = (int) ( sizeof( regf_test_file_damaged_data_values ) / sizeof( regf_test_file_damaged_data_values_t ) );

	for( test_number = 0;
	     test_number < number_of_test_values;
	     test_number++ )
	{
		damaged_values = &( regf_test_file_damaged_data_values[ test_number ] );

		hive_data = regf_test_data_generate_hive(
		             &hive_data_size );

		REGF_TEST_ASSERT_IS_NOT_NULL(
		 "hive_data",
		 hive_data );

		for( byte_index = 0;
		     byte_index < (size_t) damaged_values->value_size;
		     byte_index++ )
		{
			hive_data[ 4096 + damaged_values->offset + byte_index ] = (uint8_t) ( damaged_values->value >> ( byte_index * 8 ) );
		}
		result = regf_test_open_file_io_handle(
		          &file_io_handle,
		          hive_data,
		          hive_data_size,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libregf_file_initialize(
		          &file,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libregf_file_open_file_io_handle(
		          file,
		          file_io_handle,
		          LIBREGF_OPEN_READ,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 damaged_values->open_result );

		if( result == 1 )
		{
			result = libregf_file_is_corrupted(
			          file,
			          &error );

			REGF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 damaged_values->file_is_corrupted );

			if( damaged_values->key_path == NULL )
			{
				result = libregf_file_get_root_key(
				          file,
				          &key,
				          &error );
			}
			else
			{
				result = libregf_file_get_key_by_utf8_path(
				          file,
				          (uint8_t *) damaged_values->key_path,
				          narrow_string_length(
				          damaged_values->key_path ),
				          &key,
				          &error );
			}
			REGF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 damaged_values->key_result );

		}
		if( key != NULL )
		{
			result = libregf_key_is_corrupted(
			          key,
			          &error );

			REGF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 damaged_values->key_is_corrupted );

			result = libregf_key_get_number_of_values(
			          key,
			          &number_of_elements,
			          &error );

			REGF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			REGF_TEST_ASSERT_EQUAL_INT(
			 "number_of_values",
			 number_of_elements,
			 damaged_values->number_of_values );

			result = libregf_key_get_number_of_sub_keys(
			          key,
			          &number_of_elements,
			          &error );

			REGF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			REGF_TEST_ASSERT_EQUAL_INT(
			 "number_of_sub_keys",
			 number_of_elements,
			 damaged_values->number_of_sub_keys );

			if( damaged_values->value_name != NULL )
			{
				result = libregf_key_get_value_by_utf8_name(
				          key,
				          (uint8_t *) damaged_values->value_name,
				          narrow_string_length(
				          damaged_values->value_name ),
				          &value,
				          &error );

				REGF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 damaged_values->value_result );

			}
		}
		if( value != NULL )
		{
			result = libregf_value_is_corrupted(
			          value,
			          &error );

			REGF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 damaged_values->value_is_corrupted );

			result = libregf_value_get_value_data_size(
			          value,
			          &value_data_size,
			          &error );

			if( damaged_values->value_data_size == -1 )
			{
				REGF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 -1 );
			}
			else
			{
				REGF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				REGF_TEST_ASSERT_EQUAL_SIZE(
				 "value_data_size",
				 value_data_size,
				 (size_t) damaged_values->value_data_size );
			}
			result = libregf_value_free(
			          &value,
			          &error );

			REGF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		if( ( damaged_values->open_result == -1 )
		 || ( damaged_values->key_result == -1 )
		 || ( damaged_values->value_result == -1 )
		 || ( ( damaged_values->value_result == 1 )
		  &&  ( damaged_values->value_data_size == -1 ) ) )
		{
			REGF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );
		}
		libcerror_error_free(
		 &error );

		if( key != NULL )
		{
			result = libregf_key_free(
			          &key,
			          &error );

			REGF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		result = libregf_file_free(
		          &file,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = regf_test_close_file_io_handle(
		          &file_io_handle,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		memory_free(
		 hive_data );

		hive_data = NULL;
	}
	return( 1 );

on_error:
	fprintf(
	 stdout,
	 "Damaged data test: %d failed.\n",
	 test_number );

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( value != NULL )
	{
		libregf_value_free(
		 &value,
		 NULL );
	}
	if( key != NULL )
	{
		libregf_key_free(
		 &key,
		 NULL );
	}
	if( file != NULL )
	{
		libregf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( hive_data != NULL )
	{
		memory_free(
		 hive_data );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

/* Tests internal error cases of libregf_file functions
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_internal_errors(
     void )
{
	uint8_t utf8_path[ 9 ]    = "Software";
	uint16_t utf16_path[ 9 ]  = { 'S', 'o', 'f', 't', 'w', 'a', 'r', 'e', 0 };

	libcerror_error_t *error               = NULL;
	libregf_file_t *file                   = NULL;
	libregf_internal_file_t *internal_file = NULL;
	libregf_io_handle_t *saved_io_handle   = NULL;
	libregf_key_t *key                     = NULL;
	int ascii_codepage                     = 0;
	int result                             = 0;

	result = libregf_file_initialize(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_file = (libregf_internal_file_t *) file;

	/* Test internal_file_open_read error cases
	 */
	result = libregf_internal_file_open_read(
	          NULL,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_internal_file_open_read(
	          internal_file,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test internal_file_read_hive_bins error cases
	 */
	result = libregf_internal_file_read_hive_bins(
	          NULL,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_internal_file_read_hive_bins(
	          internal_file,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test internal_file_read_dirty_vector error cases
	 */
	result = libregf_internal_file_read_dirty_vector(
	          NULL,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_internal_file_read_dirty_vector(
	          internal_file,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test unopened file getters (missing file_header / hive_bins_list)
	 */
	result = libregf_file_get_root_key(
	          file,
	          &key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_file_get_key_by_utf8_path(
	          file,
	          utf8_path,
	          8,
	          &key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_file_get_key_by_utf16_path(
	          file,
	          utf16_path,
	          8,
	          &key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test missing io_handle
	 */
	saved_io_handle          = internal_file->io_handle;
	internal_file->io_handle = NULL;

	result = libregf_internal_file_open_read(
	          internal_file,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_internal_file_read_hive_bins(
	          internal_file,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_file_is_corrupted(
	          file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_file_get_ascii_codepage(
	          file,
	          &ascii_codepage,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_file_set_ascii_codepage(
	          file,
	          LIBREGF_CODEPAGE_WINDOWS_1252,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_file_signal_abort(
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	internal_file->io_handle = saved_io_handle;

	result = libregf_file_free(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( ( internal_file != NULL )
	 && ( saved_io_handle != NULL ) )
	{
		internal_file->io_handle = saved_io_handle;
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libregf_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

#if defined( REGF_TEST_RWLOCK_HOOKS )

/* Tests the libregf_file functions with failing read/write locks
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_lock_errors(
     void )
{
	uint16_t utf16_path[ 9 ]         = { 'S', 'o', 'f', 't', 'w', 'a', 'r', 'e', 0 };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libregf_file_t *file             = NULL;
	libregf_key_t *key               = NULL;
	uint8_t *hive_data               = NULL;
	size_t hive_data_size            = 0;
	uint32_t file_type               = 0;
	uint32_t major_version           = 0;
	uint32_t minor_version           = 0;
	int ascii_codepage               = 0;
	int result                       = 0;

	hive_data = regf_test_data_generate_hive(
	             &hive_data_size );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "hive_data",
	 hive_data );

	result = regf_test_open_file_io_handle(
	          &file_io_handle,
	          hive_data,
	          hive_data_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_initialize(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test the functions with pthread_rwlock_rdlock or pthread_rwlock_wrlock failing
	 * in libcthreads_read_write_lock_grab_for_read or libcthreads_read_write_lock_grab_for_write
	 */
	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_file_is_corrupted(
	  file,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_file_get_ascii_codepage(
	  file,
	  &ascii_codepage,
	  &error ),
	 error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 (int) ascii_codepage,
	 0 );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_file_get_format_version(
	  file,
	  &major_version,
	  &minor_version,
	  &error ),
	 error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "major_version",
	 (int) major_version,
	 0 );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_file_get_type(
	  file,
	  &file_type,
	  &error ),
	 error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "file_type",
	 (int) file_type,
	 0 );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_file_set_ascii_codepage(
	  file,
	  LIBREGF_CODEPAGE_WINDOWS_1251,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_file_get_root_key(
	  file,
	  &key,
	  &error ),
	 error );

	REGF_TEST_ASSERT_IS_NULL(
	 "key",
	 key );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_file_get_key_by_utf8_path(
	  file,
	  (uint8_t *) "Software",
	  8,
	  &key,
	  &error ),
	 error );

	REGF_TEST_ASSERT_IS_NULL(
	 "key",
	 key );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_file_get_key_by_utf16_path(
	  file,
	  utf16_path,
	  8,
	  &key,
	  &error ),
	 error );

	REGF_TEST_ASSERT_IS_NULL(
	 "key",
	 key );

	/* Test the getter and setter functions with pthread_rwlock_unlock failing
	 */
	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_file_is_corrupted(
	  file,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_file_get_ascii_codepage(
	  file,
	  &ascii_codepage,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_file_get_format_version(
	  file,
	  &major_version,
	  &minor_version,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_file_get_type(
	  file,
	  &file_type,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_file_set_ascii_codepage(
	  file,
	  LIBREGF_CODEPAGE_WINDOWS_1251,
	  &error ),
	 error );

	/* Test libregf_file_close with failing read/write locks
	 * Note the file is closed although libregf_file_close reports the release failure
	 */
	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_file_close(
	  file,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_file_close(
	  file,
	  &error ),
	 error );

	result = libregf_file_free(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = regf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 hive_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libregf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( hive_data != NULL )
	{
		memory_free(
		 hive_data );
	}
	return( 0 );
}

#endif /* defined( REGF_TEST_RWLOCK_HOOKS ) */

#if defined( HAVE_REGF_TEST_MEMORY ) && defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

/* Tests opening a file and retrieving keys with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_memory_errors(
     void )
{
	uint16_t utf16_path[ 9 ]         = { 'S', 'o', 'f', 't', 'w', 'a', 'r', 'e', 0 };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libregf_file_t *file             = NULL;
	libregf_key_t *key               = NULL;
	uint8_t *hive_data               = NULL;
	size_t hive_data_size            = 0;
	int result                       = 0;
	int test_number                  = 0;

	hive_data = regf_test_data_generate_hive(
	             &hive_data_size );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "hive_data",
	 hive_data );

	result = regf_test_open_file_io_handle(
	          &file_io_handle,
	          hive_data,
	          hive_data_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_initialize(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libregf_file_open_file_io_handle with malloc, memset and memcpy failing
	 */
	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_malloc_attempts_before_fail,
	 test_number,
	 result,
	 libregf_file_open_file_io_handle(
	  file,
	  file_io_handle,
	  LIBREGF_OPEN_READ,
	  &error ),
	 ( (libregf_internal_file_t *) file )->hive_bins_list,
	 error );

	result = libregf_file_close(
	  file,
	  &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_memset_attempts_before_fail,
	 test_number,
	 result,
	 libregf_file_open_file_io_handle(
	  file,
	  file_io_handle,
	  LIBREGF_OPEN_READ,
	  &error ),
	 ( (libregf_internal_file_t *) file )->hive_bins_list,
	 error );

	result = libregf_file_close(
	  file,
	  &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( OPTIMIZATION_DISABLED )

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_memcpy_attempts_before_fail,
	 test_number,
	 result,
	 libregf_file_open_file_io_handle(
	  file,
	  file_io_handle,
	  LIBREGF_OPEN_READ,
	  &error ),
	 ( (libregf_internal_file_t *) file )->hive_bins_list,
	 error );

	result = libregf_file_close(
	  file,
	  &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#endif /* defined( OPTIMIZATION_DISABLED ) */

	result = libregf_file_open_file_io_handle(
	  file,
	  file_io_handle,
	  LIBREGF_OPEN_READ,
	  &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libregf_file_get_root_key and libregf_file_get_key_by_utf8_path with malloc failing
	 */
	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_malloc_attempts_before_fail,
	 test_number,
	 result,
	 libregf_file_get_root_key(
	  file,
	  &key,
	  &error ),
	 key,
	 error );

	result = libregf_key_free(
	  &key,
	  &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_malloc_attempts_before_fail,
	 test_number,
	 result,
	 libregf_file_get_key_by_utf8_path(
	  file,
	  (uint8_t *) "System\\LeafKey",
	  14,
	  &key,
	  &error ),
	 key,
	 error );

	result = libregf_key_free(
	  &key,
	  &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_malloc_attempts_before_fail,
	 test_number,
	 result,
	 libregf_file_get_key_by_utf16_path(
	  file,
	  utf16_path,
	  8,
	  &key,
	  &error ),
	 key,
	 error );

	result = libregf_key_free(
	  &key,
	  &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_free(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = regf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 hive_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( key != NULL )
	{
		libregf_key_free(
		 &key,
		 NULL );
	}
	if( file != NULL )
	{
		libregf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( hive_data != NULL )
	{
		memory_free(
		 hive_data );
	}
	return( 0 );
}

#endif /* defined( HAVE_REGF_TEST_MEMORY ) && defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

/* File IO handle on a buffer with functions that fail on demand
 */
typedef struct regf_test_file_io_handle_data regf_test_file_io_handle_data_t;

struct regf_test_file_io_handle_data
{
	const uint8_t *data;
	size_t data_size;
	off64_t offset;
	int is_open;

	/* The number of reads that succeed before one fails or -1
	 */
	int number_of_reads_before_fail;

	int open_fails;
	int close_fails;
	int is_open_fails;
};

/* Opens the file IO handle
 * Returns 1 if successful or -1 on error
 */
int regf_test_file_io_handle_data_open(
     regf_test_file_io_handle_data_t *io_handle,
     int access_flags REGF_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error REGF_TEST_ATTRIBUTE_UNUSED )
{
	REGF_TEST_UNREFERENCED_PARAMETER( access_flags )
	REGF_TEST_UNREFERENCED_PARAMETER( error )

	if( io_handle->open_fails != 0 )
	{
		return( -1 );
	}
	io_handle->is_open = 1;

	return( 1 );
}

/* Closes the file IO handle
 * Returns 0 if successful or -1 on error
 */
int regf_test_file_io_handle_data_close(
     regf_test_file_io_handle_data_t *io_handle,
     libcerror_error_t **error REGF_TEST_ATTRIBUTE_UNUSED )
{
	REGF_TEST_UNREFERENCED_PARAMETER( error )

	if( io_handle->close_fails != 0 )
	{
		return( -1 );
	}
	io_handle->is_open = 0;

	return( 0 );
}

/* Reads from the buffer
 * Returns the number of bytes read or -1 on error
 */
ssize_t regf_test_file_io_handle_data_read(
         regf_test_file_io_handle_data_t *io_handle,
         uint8_t *buffer,
         size_t size,
         libcerror_error_t **error REGF_TEST_ATTRIBUTE_UNUSED )
{
	REGF_TEST_UNREFERENCED_PARAMETER( error )

	if( io_handle->number_of_reads_before_fail == 0 )
	{
		io_handle->number_of_reads_before_fail = -1;

		return( -1 );
	}
	else if( io_handle->number_of_reads_before_fail > 0 )
	{
		io_handle->number_of_reads_before_fail--;
	}
	if( (size64_t) io_handle->offset >= (size64_t) io_handle->data_size )
	{
		return( 0 );
	}
	if( size > ( io_handle->data_size - (size_t) io_handle->offset ) )
	{
		size = io_handle->data_size - (size_t) io_handle->offset;
	}
	memory_copy(
	 buffer,
	 &( io_handle->data[ io_handle->offset ] ),
	 size );

	io_handle->offset += size;

	return( (ssize_t) size );
}

/* Seeks an offset in the buffer
 * Returns the offset if successful or -1 on error
 */
off64_t regf_test_file_io_handle_data_seek_offset(
         regf_test_file_io_handle_data_t *io_handle,
         off64_t offset,
         int whence REGF_TEST_ATTRIBUTE_UNUSED,
         libcerror_error_t **error REGF_TEST_ATTRIBUTE_UNUSED )
{
	REGF_TEST_UNREFERENCED_PARAMETER( whence )
	REGF_TEST_UNREFERENCED_PARAMETER( error )

	io_handle->offset = offset;

	return( offset );
}

/* Determines if the file IO handle exists
 * Returns 1 since the buffer always exists
 */
int regf_test_file_io_handle_data_exists(
     regf_test_file_io_handle_data_t *io_handle REGF_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error REGF_TEST_ATTRIBUTE_UNUSED )
{
	REGF_TEST_UNREFERENCED_PARAMETER( io_handle )
	REGF_TEST_UNREFERENCED_PARAMETER( error )

	return( 1 );
}

/* Determines if the file IO handle is open
 * Returns 1 if open, 0 if not or -1 on error
 */
int regf_test_file_io_handle_data_is_open(
     regf_test_file_io_handle_data_t *io_handle,
     libcerror_error_t **error REGF_TEST_ATTRIBUTE_UNUSED )
{
	REGF_TEST_UNREFERENCED_PARAMETER( error )

	if( io_handle->is_open_fails != 0 )
	{
		return( -1 );
	}
	return( io_handle->is_open );
}

/* Retrieves the size of the buffer
 * Returns 1 if successful or -1 on error
 */
int regf_test_file_io_handle_data_get_size(
     regf_test_file_io_handle_data_t *io_handle,
     size64_t *size,
     libcerror_error_t **error REGF_TEST_ATTRIBUTE_UNUSED )
{
	REGF_TEST_UNREFERENCED_PARAMETER( error )

	*size = (size64_t) io_handle->data_size;

	return( 1 );
}

/* Creates a file IO handle that uses the failing functions
 * Returns 1 if successful or -1 on error
 */
int regf_test_file_io_handle_data_initialize(
     libbfio_handle_t **file_io_handle,
     regf_test_file_io_handle_data_t *io_handle_data,
     libcerror_error_t **error )
{
	return( libbfio_handle_initialize(
	          file_io_handle,
	          (intptr_t *) io_handle_data,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, int, libcerror_error_t **)) &regf_test_file_io_handle_data_open,
	          (int (*)(intptr_t *, libcerror_error_t **)) &regf_test_file_io_handle_data_close,
	          (ssize_t (*)(intptr_t *, uint8_t *, size_t, libcerror_error_t **)) &regf_test_file_io_handle_data_read,
	          NULL,
	          (off64_t (*)(intptr_t *, off64_t, int, libcerror_error_t **)) &regf_test_file_io_handle_data_seek_offset,
	          (int (*)(intptr_t *, libcerror_error_t **)) &regf_test_file_io_handle_data_exists,
	          (int (*)(intptr_t *, libcerror_error_t **)) &regf_test_file_io_handle_data_is_open,
	          (int (*)(intptr_t *, size64_t *, libcerror_error_t **)) &regf_test_file_io_handle_data_get_size,
	          LIBBFIO_FLAG_IO_HANDLE_NON_MANAGED,
	          error ) );
}

/* Tests the libregf_file functions with a file IO handle that fails
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_io_handle_errors(
     void )
{
	regf_test_file_io_handle_data_t io_handle_data;

	uint8_t utf8_path[ 9 ]           = "Software";
	uint16_t utf16_path[ 9 ]         = { 'S', 'o', 'f', 't', 'w', 'a', 'r', 'e', 0 };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libregf_file_t *file             = NULL;
	libregf_key_t *key               = NULL;
	uint8_t *hive_data               = NULL;
	size_t hive_data_size            = 0;
	int result                       = 0;
	int test_number                  = 0;

	hive_data = regf_test_data_generate_hive(
	             &hive_data_size );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "hive_data",
	 hive_data );

	io_handle_data.data                        = hive_data;
	io_handle_data.data_size                   = hive_data_size;
	io_handle_data.offset                      = 0;
	io_handle_data.is_open                     = 0;
	io_handle_data.number_of_reads_before_fail = -1;
	io_handle_data.open_fails                  = 0;
	io_handle_data.close_fails                 = 0;
	io_handle_data.is_open_fails               = 0;

	result = regf_test_file_io_handle_data_initialize(
	          &file_io_handle,
	          &io_handle_data,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_initialize(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with a file IO handle that cannot be checked for being open or that cannot be opened
	 */
	io_handle_data.is_open_fails = 1;

	result = libregf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_check_file_signature_file_io_handle(
	          file_io_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	io_handle_data.is_open_fails = 0;
	io_handle_data.open_fails    = 1;

	result = libregf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_check_file_signature_file_io_handle(
	          file_io_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	io_handle_data.open_fails = 0;

	/* Test with a file IO handle that cannot be closed
	 */
	io_handle_data.close_fails = 1;

	result = libregf_check_file_signature_file_io_handle(
	          file_io_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	io_handle_data.close_fails = 0;
	io_handle_data.is_open     = 0;

	/* Test libregf_file_open_file_io_handle with every read failing, one at a time
	 * Note that a hive bin header that cannot be read marks the file as corrupted
	 */
	for( test_number = 0;
	     test_number < 64;
	     test_number++ )
	{
		io_handle_data.number_of_reads_before_fail = test_number;

		result = libregf_file_open_file_io_handle(
		          file,
		          file_io_handle,
		          LIBREGF_OPEN_READ,
		          &error );

		if( io_handle_data.number_of_reads_before_fail != -1 )
		{
			io_handle_data.number_of_reads_before_fail = -1;

			break;
		}
		if( result == 1 )
		{
			result = libregf_file_is_corrupted(
			          file,
			          &error );

			REGF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libregf_file_close(
			          file,
			          &error );

			REGF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
		else
		{
			REGF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			REGF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test retrieving a key with the first read of its hive bin failing
	 */
	io_handle_data.number_of_reads_before_fail = 0;

	result = libregf_file_get_root_key(
	          file,
	          &key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	REGF_TEST_ASSERT_IS_NULL(
	 "key",
	 key );

	result = libregf_file_get_root_key(
	          file,
	          &key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_free(
	          &key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test retrieving a key when a key is already set
	 */
	key = (libregf_key_t *) 0x12345678UL;

	result = libregf_file_get_root_key(
	          file,
	          &key,
	          &error );

	key = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	key = (libregf_key_t *) 0x12345678UL;

	result = libregf_file_get_key_by_utf8_path(
	          file,
	          utf8_path,
	          8,
	          &key,
	          &error );

	key = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	key = (libregf_key_t *) 0x12345678UL;

	result = libregf_file_get_key_by_utf16_path(
	          file,
	          utf16_path,
	          8,
	          &key,
	          &error );

	key = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test close with the clone of the file IO handle failing to close
	 */
	( (libregf_internal_file_t *) file )->file_io_handle_opened_in_library = 1;

	io_handle_data.close_fails = 1;

	result = libregf_file_close(
	          file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	io_handle_data.close_fails = 0;

	/* Test close of a file that is not open
	 */
	result = libregf_file_close(
	          file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_file_free(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 hive_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( key != NULL )
	{
		libregf_key_free(
		 &key,
		 NULL );
	}
	if( file != NULL )
	{
		libregf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( hive_data != NULL )
	{
		memory_free(
		 hive_data );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

/* Tests the libregf_file open functions with invalid arguments
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_open_invalid_arguments(
     void )
{
	libregf_file_t *file     = NULL;
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = libregf_file_initialize(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_open(
	          file,
	          "regf_test_file_nonexistent.dat",
	          0,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_UNSUPPORTED_VALUE );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libcerror_error_free(
	 &error );

	result = libregf_file_open_file_io_handle(
	          file,
	          NULL,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_file_free(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libregf_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

#if defined( HAVE_REGF_TEST_MEMORY ) && defined( REGF_TEST_RWLOCK_HOOKS ) && defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

/* Tests the libregf_file initialize, open and close functions with failing functions
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_initialize_close_errors(
     void )
{
	libregf_file_t *file     = NULL;
	uint8_t *hive_data       = NULL;
	size_t hive_data_size    = 0;
	int test_number          = 0;
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test libregf_file_initialize with the creation of the IO handle or read/write lock failing
	 */
	regf_test_malloc_attempts_before_fail = 1;

	result = libregf_file_initialize(
	          &file,
	          &error );

	if( regf_test_malloc_attempts_before_fail != -1 )
	{
		regf_test_malloc_attempts_before_fail = -1;

		libregf_file_free(
		 &file,
		 NULL );
	}
	else
	{
		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		REGF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );
	}
	libcerror_error_free(
	 &error );

	regf_test_pthread_rwlock_init_attempts_before_fail = 0;

	result = libregf_file_initialize(
	          &file,
	          &error );

	if( regf_test_pthread_rwlock_init_attempts_before_fail != -1 )
	{
		regf_test_pthread_rwlock_init_attempts_before_fail = -1;
	}
	else
	{
		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		REGF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );
	}
	libcerror_error_free(
	 &error );

	REGF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	/* Test libregf_file_free with pthread_rwlock_destroy failing
	 */
	result = libregf_file_initialize(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	regf_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = libregf_file_free(
	          &file,
	          &error );

	if( regf_test_pthread_rwlock_destroy_attempts_before_fail != -1 )
	{
		regf_test_pthread_rwlock_destroy_attempts_before_fail = -1;
	}
	else
	{
		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		REGF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );
	}
	libcerror_error_free(
	 &error );

	REGF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	hive_data = regf_test_data_generate_hive(
	             &hive_data_size );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "hive_data",
	 hive_data );

	result = regf_test_data_write_file(
	          "regf_test_file_close.dat",
	          hive_data,
	          hive_data_size );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libregf_file_open with malloc failing
	 */
	result = libregf_file_initialize(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_malloc_attempts_before_fail,
	 test_number,
	 result,
	 libregf_file_open(
	  file,
	  "regf_test_file_close.dat",
	  LIBREGF_OPEN_READ,
	  &error ),
	 ( (libregf_internal_file_t *) file )->file_io_handle,
	 error );

	/* Test the internal read functions on a file that has already been read
	 */
	result = libregf_internal_file_open_read(
	          (libregf_internal_file_t *) file,
	          ( (libregf_internal_file_t *) file )->file_io_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libregf_internal_file_read_hive_bins(
	          (libregf_internal_file_t *) file,
	          ( (libregf_internal_file_t *) file )->file_io_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	( (libregf_internal_file_t *) file )->dirty_vector = (libregf_dirty_vector_t *) 0x12345678UL;

	result = libregf_internal_file_read_dirty_vector(
	          (libregf_internal_file_t *) file,
	          ( (libregf_internal_file_t *) file )->file_io_handle,
	          &error );

	( (libregf_internal_file_t *) file )->dirty_vector = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	regf_test_malloc_attempts_before_fail = 0;

	result = libregf_internal_file_read_dirty_vector(
	          (libregf_internal_file_t *) file,
	          ( (libregf_internal_file_t *) file )->file_io_handle,
	          &error );

	if( regf_test_malloc_attempts_before_fail != -1 )
	{
		regf_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		REGF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );
	}
	libcerror_error_free(
	 &error );

	( (libregf_internal_file_t *) file )->dirty_vector = NULL;

	/* Test libregf_file_close with memset failing while the IO handle is cleared
	 */
	regf_test_memset_attempts_before_fail = 0;

	result = libregf_file_close(
	          file,
	          &error );

	if( regf_test_memset_attempts_before_fail != -1 )
	{
		regf_test_memset_attempts_before_fail = -1;
	}
	else
	{
		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		REGF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );
	}
	libcerror_error_free(
	 &error );

	result = libregf_file_free(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "regf_test_file_close.dat" );

	memory_free(
	 hive_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libregf_file_free(
		 &file,
		 NULL );
	}
	if( hive_data != NULL )
	{
		memory_free(
		 hive_data );
	}
	remove(
	 "regf_test_file_close.dat" );

	return( 0 );
}

#endif /* defined( HAVE_REGF_TEST_MEMORY ) && defined( REGF_TEST_RWLOCK_HOOKS ) && defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

/* Tests the libregf_file_free function with a file IO handle that fails to close
 * Returns 1 if successful or 0 if not
 */
int regf_test_file_free_close_failure(
     void )
{
	regf_test_file_io_handle_data_t io_handle_data;

	libbfio_handle_t *file_io_handle = NULL;
	libregf_file_t *file             = NULL;
	uint8_t *hive_data               = NULL;
	size_t hive_data_size            = 0;
	libcerror_error_t *error         = NULL;
	int result                       = 0;

	hive_data = regf_test_data_generate_hive(
	             &hive_data_size );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "hive_data",
	 hive_data );

	io_handle_data.data                        = hive_data;

	io_handle_data.data_size                   = hive_data_size;

	io_handle_data.offset                      = 0;

	io_handle_data.is_open                     = 0;

	io_handle_data.number_of_reads_before_fail = -1;

	io_handle_data.open_fails                  = 0;

	io_handle_data.close_fails                 = 0;

	io_handle_data.is_open_fails               = 0;

	result = regf_test_file_io_handle_data_initialize(
	          &file_io_handle,
	          &io_handle_data,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_initialize(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBREGF_OPEN_READ,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libregf_file_free of a file that cannot be closed
	 */
	( (libregf_internal_file_t *) file )->file_io_handle_opened_in_library = 1;

	io_handle_data.close_fails = 1;

	result = libregf_file_free(
	          &file,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	REGF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	io_handle_data.close_fails = 0;

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 hive_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libregf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( hive_data != NULL )
	{
		memory_free(
		 hive_data );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libregf_file_t *file             = NULL;
	uint8_t *synthetic_data          = NULL;
	system_character_t *source       = NULL;
	system_integer_t option          = 0;
	size_t string_length             = 0;
	size_t synthetic_data_size       = 0;
	int created_synthetic            = 0;
	int result                       = 0;

	while( ( option = regf_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	if( source == NULL )
	{
		synthetic_data = regf_test_data_generate_hive(
		                  &synthetic_data_size );

		REGF_TEST_ASSERT_IS_NOT_NULL(
		 "synthetic_data",
		 synthetic_data );

		if( regf_test_data_write_file(
		     "regf_test_file_synthetic.dat",
		     synthetic_data,
		     synthetic_data_size ) != 1 )
		{
			goto on_error;
		}
		memory_free(
		 synthetic_data );

		synthetic_data    = NULL;
		source            = _SYSTEM_STRING( "regf_test_file_synthetic.dat" );
		created_synthetic = 1;
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( REGF_TEST_FILE_VERBOSE )
	libregf_notify_set_verbose(
	 1 );
	libregf_notify_set_stream(
	 stderr,
	 NULL );
#endif

	REGF_TEST_RUN(
	 "libregf_file_initialize",
	 regf_test_file_initialize );

	REGF_TEST_RUN(
	 "libregf_file_free",
	 regf_test_file_free );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        REGF_TEST_ASSERT_IS_NOT_NULL(
	         "file_io_handle",
	         file_io_handle );

	        REGF_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        REGF_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		result = libregf_check_file_signature_file_io_handle(
		          file_io_handle,
		          &error );

		REGF_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		REGF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( result != 0 )
	{
		REGF_TEST_RUN_WITH_ARGS(
		 "libregf_file_open",
		 regf_test_file_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		REGF_TEST_RUN_WITH_ARGS(
		 "libregf_file_open_wide",
		 regf_test_file_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		REGF_TEST_RUN_WITH_ARGS(
		 "libregf_file_open_file_io_handle",
		 regf_test_file_open_file_io_handle,
		 source );

		REGF_TEST_RUN(
		 "libregf_file_close",
		 regf_test_file_close );

		REGF_TEST_RUN_WITH_ARGS(
		 "libregf_file_open_close",
		 regf_test_file_open_close,
		 source );

		/* Initialize file for tests
		 */
		result = regf_test_file_open_source(
		          &file,
		          file_io_handle,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		REGF_TEST_ASSERT_IS_NOT_NULL(
		 "file",
		 file );

		REGF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		REGF_TEST_RUN_WITH_ARGS(
		 "libregf_file_signal_abort",
		 regf_test_file_signal_abort,
		 file );

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

		/* TODO: add tests for libregf_file_open_read
		 */

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

		REGF_TEST_RUN_WITH_ARGS(
		 "libregf_file_is_corrupted",
		 regf_test_file_is_corrupted,
		 file );

		REGF_TEST_RUN_WITH_ARGS(
		 "libregf_file_get_ascii_codepage",
		 regf_test_file_get_ascii_codepage,
		 file );

		REGF_TEST_RUN_WITH_ARGS(
		 "libregf_file_set_ascii_codepage",
		 regf_test_file_set_ascii_codepage,
		 file );

		REGF_TEST_RUN_WITH_ARGS(
		 "libregf_file_get_format_version",
		 regf_test_file_get_format_version,
		 file );

		REGF_TEST_RUN_WITH_ARGS(
		 "libregf_file_get_type",
		 regf_test_file_get_type,
		 file );

		REGF_TEST_RUN_WITH_ARGS(
		 "libregf_file_get_root_key",
		 regf_test_file_get_root_key,
		 file );

		REGF_TEST_RUN_WITH_ARGS(
		 "libregf_file_get_key_by_utf8_path",
		 regf_test_file_get_key_by_utf8_path,
		 file );

		REGF_TEST_RUN_WITH_ARGS(
		 "libregf_file_get_key_by_utf16_path",
		 regf_test_file_get_key_by_utf16_path,
		 file );

		/* Clean up
		 */
		result = regf_test_file_close_source(
		          &file,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		REGF_TEST_ASSERT_IS_NULL(
		 "file",
		 file );

		REGF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		REGF_TEST_ASSERT_IS_NULL(
	         "file_io_handle",
	         file_io_handle );

	        REGF_TEST_ASSERT_IS_NULL(
	         "error",
	         error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	REGF_TEST_RUN(
	 "libregf_file_format_version_1_1",
	 regf_test_file_format_version_1_1 );

	REGF_TEST_RUN(
	 "libregf_file_damaged_data",
	 regf_test_file_damaged_data );

	REGF_TEST_RUN(
	 "libregf_file_open_transaction_log",
	 regf_test_file_open_transaction_log );

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

	REGF_TEST_RUN(
	 "libregf_file_internal_errors",
	 regf_test_file_internal_errors );

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

#if defined( REGF_TEST_RWLOCK_HOOKS )

	REGF_TEST_RUN(
	 "libregf_file_lock_errors",
	 regf_test_file_lock_errors );

#endif /* defined( REGF_TEST_RWLOCK_HOOKS ) */

#if defined( HAVE_REGF_TEST_MEMORY ) && defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

	REGF_TEST_RUN(
	 "libregf_file_memory_errors",
	 regf_test_file_memory_errors );

#endif /* defined( HAVE_REGF_TEST_MEMORY ) && defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

	REGF_TEST_RUN(
	 "libregf_file_io_handle_errors",
	 regf_test_file_io_handle_errors );

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

#if defined( HAVE_REGF_TEST_MEMORY ) && defined( REGF_TEST_RWLOCK_HOOKS ) && defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

	REGF_TEST_RUN(
	 "libregf_file_initialize_close_errors",
	 regf_test_file_initialize_close_errors );

#endif /* defined( HAVE_REGF_TEST_MEMORY ) && defined( REGF_TEST_RWLOCK_HOOKS ) && defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

	REGF_TEST_RUN(
	 "libregf_file_free_close_failure",
	 regf_test_file_free_close_failure );

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

	if( created_synthetic != 0 )
	{
		remove(
		 "regf_test_file_synthetic.dat" );
	}
#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

	REGF_TEST_RUN(
	 "libregf_file_open_invalid_arguments",
	 regf_test_file_open_invalid_arguments );

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	if( synthetic_data != NULL )
	{
		memory_free(
		 synthetic_data );
	}
	if( created_synthetic != 0 )
	{
		remove(
		 "regf_test_file_synthetic.dat" );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libregf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );
}

