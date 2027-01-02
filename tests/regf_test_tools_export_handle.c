/*
 * Tools export_handle type test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "regf_test_data.h"
#include "regf_test_function_hooks.h"
#include "regf_test_libcerror.h"
#include "regf_test_macros.h"
#include "regf_test_memory.h"
#include "regf_test_unused.h"

#include "../regftools/export_handle.h"
#include "../regftools/log_handle.h"

/* Tests the export_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_export_handle_initialize(
     void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_REGF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = export_handle_initialize(
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	export_handle = (export_handle_t *) 0x12345678UL;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	export_handle = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_REGF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		regf_test_malloc_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( regf_test_malloc_attempts_before_fail != -1 )
		{
			regf_test_malloc_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
				 NULL );
			}
		}
		else
		{
			REGF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		regf_test_memset_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( regf_test_memset_attempts_before_fail != -1 )
		{
			regf_test_memset_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
				 NULL );
			}
		}
		else
		{
			REGF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_free function
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_export_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = export_handle_free(
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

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

/* Tests export_handle helpers and error cases
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_export_handle_helpers(
     void )
{
	uint8_t sample_data[ 24 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
		0x41, 0x42, 0x43, 0x44, 0x7e, 0x7f, 0x80, 0xff };

	FILE *notify_stream            = NULL;
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

#if defined( REGF_TEST_FUNCTION_HOOKS )
	int test_number                = 0;
#endif

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = tmpfile();

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	export_handle->notify_stream = notify_stream;

	/* Test signal_abort
	 */
	result = export_handle_signal_abort(
	          export_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->abort = 0;

	result = export_handle_signal_abort(
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_ascii_codepage
	 */
	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "invalid-cp" ),
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_set_ascii_codepage(
	          NULL,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test print_data
	 */
	result = export_handle_print_data(
	          export_handle,
	          notify_stream,
	          sample_data,
	          24,
	          &error );

	REGF_TEST_ASSERT_GREATER_THAN_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_print_data(
	          export_handle,
	          notify_stream,
	          sample_data,
	          16,
	          &error );

	REGF_TEST_ASSERT_GREATER_THAN_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_print_data(
	          NULL,
	          notify_stream,
	          sample_data,
	          24,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_print_data(
	          export_handle,
	          NULL,
	          sample_data,
	          24,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_print_data(
	          export_handle,
	          notify_stream,
	          NULL,
	          24,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( REGF_TEST_FUNCTION_HOOKS )
	/* Test export_handle_print_data with fprintf failing at each call site
	 */
	for( test_number = 0;
	     test_number < 20;
	     test_number++ )
	{
		regf_test_fprintf_attempts_before_fail = test_number;

		result = export_handle_print_data(
		          export_handle,
		          notify_stream,
		          sample_data,
		          24,
		          &error );

		if( regf_test_fprintf_attempts_before_fail != -1 )
		{
			regf_test_fprintf_attempts_before_fail = -1;
		}
		else
		{
			REGF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
	}
#endif /* defined( REGF_TEST_FUNCTION_HOOKS ) */

	/* Test export_filetime
	 */
	result = export_handle_export_filetime(
	          export_handle,
	          "Last written time",
	          (uint64_t) 0x01d0000000000000ULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_filetime(
	          export_handle,
	          "Zero time",
	          0,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_filetime(
	          NULL,
	          "Last written time",
	          0,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_filetime(
	          export_handle,
	          NULL,
	          0,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_REGF_TEST_MEMORY )
	/* Test export_handle_export_filetime with malloc failing
	 */
	regf_test_malloc_attempts_before_fail = 0;

	result = export_handle_export_filetime(
	          export_handle,
	          "Test",
	          (uint64_t) 0x01d0000000000000ULL,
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

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_REGF_TEST_MEMORY ) */

	/* Test open/close/export error cases
	 */
	result = export_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "nonexistent.dat" ),
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_open_input(
	          export_handle,
	          _SYSTEM_STRING( "nonexistent_export_file.dat" ),
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_close_input(
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_key(
	          NULL,
	          _SYSTEM_STRING( "\\" ),
	          1,
	          NULL,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_key_path(
	          NULL,
	          _SYSTEM_STRING( "\\" ),
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_key_path(
	          export_handle,
	          NULL,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_file(
	          NULL,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fclose(
	 notify_stream );

	notify_stream = NULL;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	return( 0 );
}

/* Tests export_handle with a synthetic REGF hive file
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_export_handle_with_input(
     void )
{
	FILE *notify_stream            = NULL;
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	log_handle_t *log_handle       = NULL;
	uint8_t *hive_data             = NULL;
	size_t hive_data_size          = 0;
	int result                     = 0;

#if defined( HAVE_REGF_TEST_MEMORY )
	int test_number                = 0;
#endif

	hive_data = regf_test_data_generate_hive(
	             &hive_data_size );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "hive_data",
	 hive_data );

	result = regf_test_data_write_file(
	          "regf_test_export_hive.dat",
	          hive_data,
	          hive_data_size );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 hive_data );

	hive_data = NULL;

	notify_stream = tmpfile();

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = log_handle_initialize(
	          &log_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = log_handle_open(
	          log_handle,
	          _SYSTEM_STRING( "export_handle_test.log" ),
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->notify_stream = notify_stream;

	result = export_handle_open_input(
	          export_handle,
	          _SYSTEM_STRING( "regf_test_export_hive.dat" ),
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test full file export with log handle
	 */
	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test export_key_path for existing and non-existing paths
	 */
	result = export_handle_export_key_path(
	          export_handle,
	          _SYSTEM_STRING( "\\Software\\Child" ),
	          log_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_key_path(
	          export_handle,
	          _SYSTEM_STRING( "\\NonExistent" ),
	          log_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test export with abort signalled
	 */
	export_handle->abort = 1;

	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	export_handle->abort = 0;

#if defined( HAVE_REGF_TEST_MEMORY )
	/* Test export_handle_export_file with malloc failing at various points
	 */
	for( test_number = 0;
	     test_number < 60;
	     test_number++ )
	{
		regf_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_file(
		          export_handle,
		          log_handle,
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

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
	}
	/* Test export_handle_export_key_path with malloc failing at various points
	 */
	for( test_number = 0;
	     test_number < 12;
	     test_number++ )
	{
		regf_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_key_path(
		          export_handle,
		          _SYSTEM_STRING( "\\Software\\Child" ),
		          log_handle,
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

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
	}
#endif /* defined( HAVE_REGF_TEST_MEMORY ) */

	/* Clean up
	 */
	result = export_handle_close_input(
	          export_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = log_handle_close(
	          log_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = log_handle_free(
	          &log_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fclose(
	 notify_stream );

	notify_stream = NULL;

	remove(
	 "regf_test_export_hive.dat" );
	remove(
	 "export_handle_test.log" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	if( hive_data != NULL )
	{
		memory_free(
		 hive_data );
	}
	remove(
	 "regf_test_export_hive.dat" );
	remove(
	 "export_handle_test.log" );

	return( 0 );
}

#if defined( HAVE_REGF_TEST_MEMORY )

/* Makes every fprintf call of export_handle_print_data fail, one at a time
 * On success the number of printed characters is returned
 */
#define REGF_TEST_ASSERT_EACH_PRINT_FAILURE( attempts_before_fail, test_number, result, call, stream, error ) \
	for( test_number = 0; \
	     test_number < 1024; \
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
		REGF_TEST_ASSERT_EQUAL_INT( \
		 "result", \
		 result, \
		 -1 ); \
	} \
	REGF_TEST_ASSERT_GREATER_THAN_INT( \
	 "result", \
	 result, \
	 0 );

/* Tests the export_handle export functions with failing memory and print functions
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_export_handle_failures(
     void )
{
	FILE *notify_stream            = NULL;
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	log_handle_t *log_handle       = NULL;
	uint8_t *hive_data             = NULL;
	size_t hive_data_size          = 0;
	int result                     = 0;
	int test_number                = 0;

	hive_data = regf_test_data_generate_hive(
	             &hive_data_size );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "hive_data",
	 hive_data );

	result = regf_test_data_write_file(
	          "regf_test_export_hive.dat",
	          hive_data,
	          hive_data_size );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = tmpfile();

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = log_handle_initialize(
	          &log_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->notify_stream = notify_stream;

	result = export_handle_open_input(
	          export_handle,
	          _SYSTEM_STRING( "regf_test_export_hive.dat" ),
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test export_handle_export_file with malloc failing
	 */
	REGF_TEST_ASSERT_EACH_INJECTION(
	 regf_test_malloc_attempts_before_fail,
	 test_number,
	 result,
	 export_handle_export_file(
	  export_handle,
	  log_handle,
	  &error ),
	 notify_stream,
	 error );

	/* Test export_handle_export_key_path with malloc failing
	 */
	REGF_TEST_ASSERT_EACH_INJECTION(
	 regf_test_malloc_attempts_before_fail,
	 test_number,
	 result,
	 export_handle_export_key_path(
	  export_handle,
	  _SYSTEM_STRING( "\\Software\\Child" ),
	  log_handle,
	  &error ),
	 notify_stream,
	 error );

	/* Test export_handle_export_file with memset failing
	 */
	REGF_TEST_ASSERT_EACH_INJECTION(
	 regf_test_memset_attempts_before_fail,
	 test_number,
	 result,
	 export_handle_export_file(
	  export_handle,
	  log_handle,
	  &error ),
	 notify_stream,
	 error );

	/* Test export_handle_export_key_path with memset failing
	 */
	REGF_TEST_ASSERT_EACH_INJECTION(
	 regf_test_memset_attempts_before_fail,
	 test_number,
	 result,
	 export_handle_export_key_path(
	  export_handle,
	  _SYSTEM_STRING( "\\Software\\Child" ),
	  log_handle,
	  &error ),
	 notify_stream,
	 error );

#if defined( OPTIMIZATION_DISABLED )

	/* Test export_handle_export_file with memcpy failing
	 */
	REGF_TEST_ASSERT_EACH_INJECTION(
	 regf_test_memcpy_attempts_before_fail,
	 test_number,
	 result,
	 export_handle_export_file(
	  export_handle,
	  log_handle,
	  &error ),
	 notify_stream,
	 error );

#endif /* defined( OPTIMIZATION_DISABLED ) */

#if defined( OPTIMIZATION_DISABLED )

	/* Test export_handle_export_key_path with memcpy failing
	 */
	REGF_TEST_ASSERT_EACH_INJECTION(
	 regf_test_memcpy_attempts_before_fail,
	 test_number,
	 result,
	 export_handle_export_key_path(
	  export_handle,
	  _SYSTEM_STRING( "\\Software\\Child" ),
	  log_handle,
	  &error ),
	 notify_stream,
	 error );

#endif /* defined( OPTIMIZATION_DISABLED ) */

#if defined( REGF_TEST_FUNCTION_HOOKS )

	/* Test export_handle_export_key_path with fprintf failing, the values of the key are printed as data
	 */
	REGF_TEST_ASSERT_EACH_INJECTION(
	 regf_test_fprintf_attempts_before_fail,
	 test_number,
	 result,
	 export_handle_export_key_path(
	  export_handle,
	  _SYSTEM_STRING( "\\Software\\Child" ),
	  log_handle,
	  &error ),
	 notify_stream,
	 error );

#endif /* defined( REGF_TEST_FUNCTION_HOOKS ) */

#if defined( REGF_TEST_FUNCTION_HOOKS )

	/* Test export_handle_print_data with fprintf failing
	 */
	REGF_TEST_ASSERT_EACH_PRINT_FAILURE(
	 regf_test_fprintf_attempts_before_fail,
	 test_number,
	 result,
	 export_handle_print_data(
	  export_handle,
	  notify_stream,
	  hive_data,
	  8,
	  &error ),
	 notify_stream,
	 error );

	REGF_TEST_ASSERT_EACH_PRINT_FAILURE(
	 regf_test_fprintf_attempts_before_fail,
	 test_number,
	 result,
	 export_handle_print_data(
	  export_handle,
	  notify_stream,
	  hive_data,
	  20,
	  &error ),
	 notify_stream,
	 error );

#endif /* defined( REGF_TEST_FUNCTION_HOOKS ) */

#if defined( REGF_TEST_RWLOCK_HOOKS )

	/* Test the print functions with grabbing and freeing read/write locks failing
	 */
	REGF_TEST_ASSERT_EACH_INJECTION(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 test_number,
	 result,
	 export_handle_export_file(
	  export_handle,
	  log_handle,
	  &error ),
	 notify_stream,
	 error );

	REGF_TEST_ASSERT_EACH_INJECTION(
	 regf_test_pthread_rwlock_destroy_attempts_before_fail,
	 test_number,
	 result,
	 export_handle_export_file(
	  export_handle,
	  log_handle,
	  &error ),
	 notify_stream,
	 error );

	REGF_TEST_ASSERT_EACH_INJECTION(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 test_number,
	 result,
	 export_handle_export_key_path(
	  export_handle,
	  _SYSTEM_STRING( "\\Software\\Child" ),
	  log_handle,
	  &error ),
	 notify_stream,
	 error );

	REGF_TEST_ASSERT_EACH_INJECTION(
	 regf_test_pthread_rwlock_destroy_attempts_before_fail,
	 test_number,
	 result,
	 export_handle_export_key_path(
	  export_handle,
	  _SYSTEM_STRING( "\\Software\\Child" ),
	  log_handle,
	  &error ),
	 notify_stream,
	 error );

	/* Test export_handle_close_input and export_handle_free with the input file failing
	 */
	regf_test_pthread_rwlock_lock_attempts_before_fail = 0;

	result = export_handle_close_input(
	          export_handle,
	          &error );

	if( regf_test_pthread_rwlock_lock_attempts_before_fail != -1 )
	{
		regf_test_pthread_rwlock_lock_attempts_before_fail = -1;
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

	regf_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = export_handle_free(
	          &export_handle,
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
	 "export_handle",
	 export_handle );

#else
	result = export_handle_close_input(
	          export_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( REGF_TEST_RWLOCK_HOOKS ) */

	result = log_handle_free(
	          &log_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fclose(
	 notify_stream );

	memory_free(
	 hive_data );

	remove(
	 "regf_test_export_hive.dat" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	if( hive_data != NULL )
	{
		memory_free(
		 hive_data );
	}
	remove(
	 "regf_test_export_hive.dat" );

	return( 0 );
}

#endif /* defined( HAVE_REGF_TEST_MEMORY ) */

/* Value data patches of the synthetic hive and the expected output
 */
typedef struct regf_test_tools_export_handle_value_data_values regf_test_tools_export_handle_value_data_values_t;

struct regf_test_tools_export_handle_value_data_values
{
	/* The offsets relative to the start of the hive bins and the 32-bit values written at them
	 */
	size_t offset;
	uint32_t value;
	size_t second_offset;
	uint32_t second_value;

	const char *expected_output;
};

regf_test_tools_export_handle_value_data_values_t regf_test_tools_export_handle_value_data_values[] = {
	/* String value of 4 zero bytes, an empty string stored with a size of 4
	 */
	{ 0x0448, 0x00000004UL, 0x0944, 0x00000000UL, "Value: 1 StrVal\nType: string (REG_SZ)\nData size: 2\nData: \n\n" },
	/* Empty string value of 4 bytes stored in the value key
	 */
	{ 0x0448, 0x80000004UL, 0x044c, 0x00000000UL, "Value: 1 StrVal\nType: string (REG_SZ)\nData size: 4\nData: \nData:\n00000000: 00 00 00 00 " },
	/* String value without data
	 */
	{ 0x0448, 0x00000000UL, 0x0000, 0x00000000UL, "Value: 1 StrVal\nType: string (REG_SZ)\nData size: 0\nData:\n\n" },
	/* 32-bit integer value with 2 bytes of data
	 */
	{ 0x0508, 0x80000002UL, 0x0000, 0x00000000UL, "Data size: 2\nMismatch in data size and that required for data type.\nData:\n00000000: 34 12 " },
	/* 32-bit integer value without data
	 */
	{ 0x0508, 0x00000000UL, 0x0000, 0x00000000UL, "(REG_DWORD_LITTLE_ENDIAN)\nData size: 0\nMismatch in data size and that required for data type.\n\n" },
	/* 64-bit integer value with 4 bytes of data
	 */
	{ 0x05c8, 0x00000004UL, 0x0000, 0x00000000UL, "Data size: 4\nMismatch in data size and that required for data type.\nData:\n00000000: ef cd ab 89 " } };

/* Tests the export of values where the data size does not match the value type
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_export_handle_value_data(
     void )
{
	char output[ 32768 ];

	FILE *notify_stream                                            = NULL;
	export_handle_t *export_handle                                 = NULL;
	libcerror_error_t *error                                       = NULL;
	log_handle_t *log_handle                                       = NULL;
	regf_test_tools_export_handle_value_data_values_t *test_values = NULL;
	uint8_t *hive_data                                             = NULL;
	size_t hive_data_size                                          = 0;
	size_t output_size                                             = 0;
	int number_of_test_values                                      = 0;
	int result                                                     = 0;
	int test_number                                                = 0;

	number_of_test_values = (int) ( sizeof( regf_test_tools_export_handle_value_data_values ) / sizeof( regf_test_tools_export_handle_value_data_values_t ) );

	for( test_number = 0;
	     test_number < number_of_test_values;
	     test_number++ )
	{
		test_values = &( regf_test_tools_export_handle_value_data_values[ test_number ] );

		hive_data = regf_test_data_generate_hive(
		             &hive_data_size );

		REGF_TEST_ASSERT_IS_NOT_NULL(
		 "hive_data",
		 hive_data );

		byte_stream_copy_from_uint32_little_endian(
		 &( hive_data[ 4096 + test_values->offset ] ),
		 test_values->value );

		if( test_values->second_offset != 0 )
		{
			byte_stream_copy_from_uint32_little_endian(
			 &( hive_data[ 4096 + test_values->second_offset ] ),
			 test_values->second_value );
		}
		result = regf_test_data_write_file(
		          "regf_test_export_value.dat",
		          hive_data,
		          hive_data_size );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		memory_free(
		 hive_data );

		hive_data = NULL;

		notify_stream = tmpfile();

		REGF_TEST_ASSERT_IS_NOT_NULL(
		 "notify_stream",
		 notify_stream );

		result = log_handle_initialize(
		          &log_handle,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		export_handle->notify_stream = notify_stream;

		result = export_handle_open_input(
		          export_handle,
		          _SYSTEM_STRING( "regf_test_export_value.dat" ),
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = export_handle_export_file(
		          export_handle,
		          log_handle,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		rewind(
		 notify_stream );

		output_size = fread(
		               output,
		               1,
		               32767,
		               notify_stream );

		output[ output_size ] = 0;

		REGF_TEST_ASSERT_IS_NOT_NULL(
		 "expected_output",
		 strstr(
		  output,
		  test_values->expected_output ) );

		result = export_handle_close_input(
		          export_handle,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = export_handle_free(
		          &export_handle,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = log_handle_free(
		          &log_handle,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fclose(
		 notify_stream );

		notify_stream = NULL;
	}
	remove(
	 "regf_test_export_value.dat" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	if( hive_data != NULL )
	{
		memory_free(
		 hive_data );
	}
	remove(
	 "regf_test_export_value.dat" );

	return( 0 );
}

#if !defined( WINAPI )

/* Tests the export_handle_export_key function with an invalid key path
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_export_handle_export_key_invalid_path(
     void )
{
	export_handle_t *export_handle = NULL;
	libregf_key_t *key             = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_key(
	          export_handle,
	          NULL,
	          0,
	          key,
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

	result = export_handle_export_key(
	          export_handle,
	          _SYSTEM_STRING( "" ),
	          (size_t) SSIZE_MAX,
	          key,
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

	result = export_handle_free(
	          &export_handle,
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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* !defined( WINAPI ) */

#if !defined( WINAPI )

/* Tests the export_handle_export_file function on a file without a root key
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_export_handle_without_root_key(
     void )
{
	char output[ 64 ];

	FILE *notify_stream            = NULL;
	export_handle_t *export_handle = NULL;
	uint8_t *hive_data             = NULL;
	size_t hive_data_size          = 0;
	size_t read_count              = 0;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	hive_data = regf_test_data_generate_hive(
	             &hive_data_size );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "hive_data",
	 hive_data );

	/* A file of an unknown type has no hive bins and therefore no root key
	 */
	hive_data[ 28 ] = 99;

	hive_data[ 508 ] ^= 99;

	result = regf_test_data_write_file(
	          "regf_test_export_no_root.dat",
	          hive_data,
	          4096 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 hive_data );

	hive_data = NULL;

	notify_stream = tmpfile();

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->notify_stream = notify_stream;

	result = export_handle_open_input(
	          export_handle,
	          _SYSTEM_STRING( "regf_test_export_no_root.dat" ),
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_file(
	          export_handle,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	rewind(
	 notify_stream );

	read_count = fread( output, 1, 63, notify_stream );

	output[ read_count ] = 0;

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "output",
	 strstr(
	  output,
	  "No root key\n" ) );

	result = export_handle_close_input(
	          export_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fclose(
	 notify_stream );

	remove(
	 "regf_test_export_no_root.dat" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	if( hive_data != NULL )
	{
		memory_free(
		 hive_data );
	}
	remove(
	 "regf_test_export_no_root.dat" );

	return( 0 );
}

#endif /* !defined( WINAPI ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc REGF_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] REGF_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc REGF_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] REGF_TEST_ATTRIBUTE_UNUSED )
#endif
{
	REGF_TEST_UNREFERENCED_PARAMETER( argc )
	REGF_TEST_UNREFERENCED_PARAMETER( argv )

	REGF_TEST_RUN(
	 "export_handle_initialize",
	 regf_test_tools_export_handle_initialize );

	REGF_TEST_RUN(
	 "export_handle_free",
	 regf_test_tools_export_handle_free );

	REGF_TEST_RUN(
	 "export_handle_helpers",
	 regf_test_tools_export_handle_helpers );

	REGF_TEST_RUN(
	 "export_handle_with_input",
	 regf_test_tools_export_handle_with_input );

#if defined( HAVE_REGF_TEST_MEMORY )

	REGF_TEST_RUN(
	 "export_handle_failures",
	 regf_test_tools_export_handle_failures );

#endif /* defined( HAVE_REGF_TEST_MEMORY ) */

	REGF_TEST_RUN(
	 "export_handle_value_data",
	 regf_test_tools_export_handle_value_data );

#if !defined( WINAPI )

	REGF_TEST_RUN(
	 "export_handle_export_key_invalid_path",
	 regf_test_tools_export_handle_export_key_invalid_path );

#endif /* !defined( WINAPI ) */

#if !defined( WINAPI )

	REGF_TEST_RUN(
	 "export_handle_export_file_without_root_key",
	 regf_test_tools_export_handle_without_root_key );

#endif /* !defined( WINAPI ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
