/*
 * Library value type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "regf_test_data.h"
#include "regf_test_functions.h"
#include "regf_test_function_hooks.h"
#include "regf_test_libbfio.h"
#include "regf_test_libcerror.h"
#include "regf_test_libregf.h"
#include "regf_test_macros.h"
#include "regf_test_memory.h"
#include "regf_test_unused.h"

#include "../libregf/libregf_definitions.h"
#include "../libregf/libregf_io_handle.h"
#include "../libregf/libregf_value.h"
#include "../libregf/libregf_value_item.h"

#if !defined( LIBREGF_HAVE_BFIO )

LIBREGF_EXTERN \
int libregf_file_open_file_io_handle(
     libregf_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libregf_error_t **error );

#endif /* !defined( LIBREGF_HAVE_BFIO ) */

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

/* Tests the libregf_value_initialize function
 * Returns 1 if successful or 0 if not
 */
int regf_test_value_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	libregf_io_handle_t *io_handle   = NULL;
	libregf_value_t *value           = NULL;
	libregf_value_item_t *value_item = NULL;
	int result                       = 0;

#if defined( HAVE_REGF_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 1;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	result = libregf_io_handle_initialize(
	          &io_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_item_initialize(
	          &value_item,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case
	 */
	result = libregf_value_initialize(
	          &value,
	          io_handle,
	          NULL,
	          0,
	          value_item,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "value",
	 value );

	REGF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libregf_value_free(
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libregf_value_initialize(
	          NULL,
	          io_handle,
	          NULL,
	          0,
	          value_item,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	value = (libregf_value_t *) 0x12345678UL;

	result = libregf_value_initialize(
	          &value,
	          io_handle,
	          NULL,
	          0,
	          value_item,
	          &error );

	value = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_initialize(
	          &value,
	          io_handle,
	          NULL,
	          0,
	          NULL,
	          &error );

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

		result = libregf_value_initialize(
		          &value,
		          io_handle,
		          NULL,
		          0,
		          value_item,
		          &error );

		if( regf_test_malloc_attempts_before_fail != -1 )
		{
			regf_test_malloc_attempts_before_fail = -1;

			if( value != NULL )
			{
				libregf_value_free(
				 &value,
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

		result = libregf_value_initialize(
		          &value,
		          io_handle,
		          NULL,
		          0,
		          value_item,
		          &error );

		if( regf_test_memset_attempts_before_fail != -1 )
		{
			regf_test_memset_attempts_before_fail = -1;

			if( value != NULL )
			{
				libregf_value_free(
				 &value,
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

	result = libregf_value_item_free(
	          &value_item,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_io_handle_free(
	          &io_handle,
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
	if( value != NULL )
	{
		libregf_value_free(
		 &value,
		 NULL );
	}
	if( value_item != NULL )
	{
		libregf_value_item_free(
		 &value_item,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libregf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

/* Tests the libregf_value_free function
 * Returns 1 if successful or 0 if not
 */
int regf_test_value_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libregf_value_free(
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

/* Tests all libregf_value getters against synthetic hive values
 * Returns 1 if successful or 0 if not
 */
int regf_test_value_getters(
     void )
{
	uint8_t byte_buffer[ 64 ];
	uint8_t utf8_buffer[ 64 ];
	uint16_t utf16_buffer[ 64 ];

	libbfio_handle_t *file_io_handle      = NULL;
	libcerror_error_t *error              = NULL;
	libregf_file_t *file                  = NULL;
	libregf_key_t *root_key               = NULL;
	libregf_key_t *software_key           = NULL;
	libregf_multi_string_t *multi_string  = NULL;
	libregf_value_t *value                = NULL;
	uint8_t *big_buffer                   = NULL;
	uint8_t *hive_data                    = NULL;
	off64_t offset                        = 0;
	size_t hive_data_size                 = 0;
	size_t size                           = 0;
	uint64_t value_64bit                  = 0;
	uint32_t value_32bit                  = 0;
	uint32_t value_type                   = 0;
	int number_of_strings                 = 0;
	int result                            = 0;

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

	result = libregf_file_get_root_key(
	          file,
	          &root_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 1. Test StrVal (REG_SZ)
	 */
	result = libregf_key_get_value_by_utf8_name(
	          root_key,
	          (uint8_t *) "StrVal",
	          6,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_is_corrupted(
	          value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libregf_value_get_offset(
	          value,
	          &offset,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_name_size(
	          value,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 6 );

	result = libregf_value_get_name(
	          value,
	          byte_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_utf8_name_size(
	          value,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 7 );

	result = libregf_value_get_utf8_name(
	          value,
	          utf8_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_utf16_name_size(
	          value,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 7 );

	result = libregf_value_get_utf16_name(
	          value,
	          utf16_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_value_type(
	          value,
	          &value_type,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_UINT32(
	 "value_type",
	 value_type,
	 (uint32_t) LIBREGF_VALUE_TYPE_STRING );

	result = libregf_value_get_value_data_size(
	          value,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 12 );

	result = libregf_value_get_value_data(
	          value,
	          byte_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_value_utf8_string_size(
	          value,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 6 );

	result = libregf_value_get_value_utf8_string(
	          value,
	          utf8_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_value_utf16_string_size(
	          value,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 6 );

	result = libregf_value_get_value_utf16_string(
	          value,
	          utf16_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases on StrVal (NULL args, small buffers, wrong type getters)
	 */
	result = libregf_value_is_corrupted(
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_offset(
	          NULL,
	          &offset,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_offset(
	          value,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_name_size(
	          NULL,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_name(
	          NULL,
	          byte_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_utf8_name_size(
	          NULL,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_utf8_name(
	          NULL,
	          utf8_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_utf16_name_size(
	          NULL,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_utf16_name(
	          NULL,
	          utf16_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_type(
	          NULL,
	          &value_type,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_data_size(
	          NULL,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_data(
	          NULL,
	          byte_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_32bit(
	          NULL,
	          &value_32bit,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_32bit(
	          value,
	          &value_32bit,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_64bit(
	          NULL,
	          &value_64bit,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_64bit(
	          value,
	          &value_64bit,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_utf8_string_size(
	          NULL,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_utf8_string(
	          NULL,
	          utf8_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_utf16_string_size(
	          NULL,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_utf16_string(
	          NULL,
	          utf16_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_binary_data_size(
	          NULL,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_binary_data(
	          NULL,
	          byte_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_multi_string(
	          NULL,
	          &multi_string,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_multi_string(
	          value,
	          &multi_string,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Additional error cases on StrVal (NULL output pointers, small buffers)
	 */
	result = libregf_value_get_name_size(
	          value,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_name(
	          value,
	          NULL,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_name(
	          value,
	          byte_buffer,
	          1,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_utf8_name_size(
	          value,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_utf8_name(
	          value,
	          utf8_buffer,
	          1,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_utf16_name_size(
	          value,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_utf16_name(
	          value,
	          utf16_buffer,
	          1,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_type(
	          value,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_data_size(
	          value,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_data(
	          value,
	          NULL,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_data(
	          value,
	          byte_buffer,
	          1,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_32bit(
	          value,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_64bit(
	          value,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_utf8_string_size(
	          value,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_utf8_string(
	          value,
	          utf8_buffer,
	          1,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_utf16_string_size(
	          value,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_utf16_string(
	          value,
	          utf16_buffer,
	          1,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_binary_data_size(
	          value,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_binary_data(
	          value,
	          NULL,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_multi_string(
	          value,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_free(
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 2. Test DwordLE and DwordBE
	 */
	result = libregf_key_get_value_by_utf8_name(
	          root_key,
	          (uint8_t *) "DwordLE",
	          7,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_value_32bit(
	          value,
	          &value_32bit,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 0x12345678UL );

	result = libregf_value_free(
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_value_by_utf8_name(
	          root_key,
	          (uint8_t *) "DwordBE",
	          7,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_value_32bit(
	          value,
	          &value_32bit,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 0x12345678UL );

	result = libregf_value_free(
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 3. Test QwordLE
	 */
	result = libregf_key_get_value_by_utf8_name(
	          root_key,
	          (uint8_t *) "QwordLE",
	          7,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_value_64bit(
	          value,
	          &value_64bit,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 0x0123456789abcdefULL );

	result = libregf_value_free(
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 4. Test BinVal
	 */
	result = libregf_key_get_value_by_utf8_name(
	          root_key,
	          (uint8_t *) "BinVal",
	          6,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_value_binary_data_size(
	          value,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 6 );

	result = libregf_value_get_value_binary_data(
	          value,
	          byte_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_free(
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 5. Test MultiStr (REG_MULTI_SZ)
	 */
	result = libregf_key_get_value_by_utf8_name(
	          root_key,
	          (uint8_t *) "MultiStr",
	          8,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_value_multi_string(
	          value,
	          &multi_string,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "multi_string",
	 multi_string );

	result = libregf_multi_string_get_number_of_strings(
	          multi_string,
	          &number_of_strings,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "number_of_strings",
	 number_of_strings,
	 2 );

	result = libregf_multi_string_free(
	          &multi_string,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_free(
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 6. Test Software\BigData (db large value data block, 16400 bytes) and Software\UVal (UTF-16 name)
	 */
	result = libregf_key_get_sub_key_by_utf8_name(
	          root_key,
	          (uint8_t *) "Software",
	          8,
	          &software_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_value_by_utf8_name(
	          software_key,
	          (uint8_t *) "BigData",
	          7,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_value_data_size(
	          value,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 16400 );

	big_buffer = (uint8_t *) memory_allocate(
	                          16400 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "big_buffer",
	 big_buffer );

	result = libregf_value_get_value_data(
	          value,
	          big_buffer,
	          16400,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_UINT8(
	 "big_buffer[0]",
	 big_buffer[ 0 ],
	 0x00 );

	REGF_TEST_ASSERT_EQUAL_UINT8(
	 "big_buffer[16344]",
	 big_buffer[ 16344 ],
	 0x55 );

	result = libregf_value_get_value_binary_data_size(
	          value,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_value_binary_data(
	          value,
	          big_buffer,
	          16400,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 big_buffer );

	big_buffer = NULL;

	result = libregf_value_free(
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_value_by_utf8_name(
	          software_key,
	          (uint8_t *) "UVal",
	          4,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_utf8_name_size(
	          value,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_utf8_name(
	          value,
	          utf8_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_utf16_name_size(
	          value,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_utf16_name(
	          value,
	          utf16_buffer,
	          64,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_free(
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Clean up
	 */
	result = libregf_key_free(
	          &software_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_free(
	          &root_key,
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
	 hive_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( multi_string != NULL )
	{
		libregf_multi_string_free(
		 &multi_string,
		 NULL );
	}
	if( big_buffer != NULL )
	{
		memory_free(
		 big_buffer );
	}
	if( value != NULL )
	{
		libregf_value_free(
		 &value,
		 NULL );
	}
	if( software_key != NULL )
	{
		libregf_key_free(
		 &software_key,
		 NULL );
	}
	if( root_key != NULL )
	{
		libregf_key_free(
		 &root_key,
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

/* Tests internal missing-member error cases on libregf_value_t
 * Returns 1 if successful or 0 if not
 */
int regf_test_value_internal_errors(
     void )
{
	uint8_t byte_buffer[ 16 ];
	uint16_t utf16_buffer[ 16 ];

	libcerror_error_t *error                 = NULL;
	libregf_internal_value_t *internal_value = NULL;
	libregf_io_handle_t *io_handle           = NULL;
	libregf_value_t *value                   = NULL;
	libregf_value_item_t *value_item         = NULL;
	size_t size                              = 0;
	int result                               = 0;

	result = libregf_io_handle_initialize(
	          &io_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_item_initialize(
	          &value_item,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_initialize(
	          &value,
	          NULL,
	          NULL,
	          0,
	          value_item,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_utf8_name_size(
	          value,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_utf8_name(
	          value,
	          byte_buffer,
	          16,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_utf16_name_size(
	          value,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_utf16_name(
	          value,
	          utf16_buffer,
	          16,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_utf8_string_size(
	          value,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_utf8_string(
	          value,
	          byte_buffer,
	          16,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_utf16_string_size(
	          value,
	          &size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libregf_value_get_value_utf16_string(
	          value,
	          utf16_buffer,
	          16,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	internal_value = (libregf_internal_value_t *) value;
	internal_value->io_handle = io_handle;

	result = libregf_value_free(
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_item_free(
	          &value_item,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_io_handle_free(
	          &io_handle,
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
	if( value != NULL )
	{
		libregf_value_free(
		 &value,
		 NULL );
	}
	if( value_item != NULL )
	{
		libregf_value_item_free(
		 &value_item,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libregf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

#if defined( REGF_TEST_RWLOCK_HOOKS )

/* Tests the libregf_value functions with failing read/write locks
 * Returns 1 if successful or 0 if not
 */
int regf_test_value_lock_errors(
     void )
{
	uint8_t byte_buffer[ 64 ];
	uint16_t utf16_buffer[ 64 ];

	libbfio_handle_t *file_io_handle     = NULL;
	libcerror_error_t *error             = NULL;
	libregf_file_t *file                 = NULL;
	libregf_key_t *root_key              = NULL;
	libregf_multi_string_t *multi_string = NULL;
	libregf_value_t *value               = NULL;
	uint8_t *hive_data                   = NULL;
	off64_t offset                       = 0;
	size_t hive_data_size                = 0;
	size_t size                          = 0;
	uint64_t value_64bit                 = 0;
	uint32_t value_32bit                 = 0;
	int result                           = 0;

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

	result = libregf_file_get_root_key(
	          file,
	          &root_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_value_by_utf8_name(
	          root_key,
	          (uint8_t *) "StrVal",
	          6,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test the getter functions with pthread_rwlock_rdlock or pthread_rwlock_wrlock failing
	 * in libcthreads_read_write_lock_grab_for_read or libcthreads_read_write_lock_grab_for_write
	 */
	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_value_is_corrupted(
	  value,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_value_get_offset(
	  value,
	  &offset,
	  &error ),
	 error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "offset",
	 (int) offset,
	 0 );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_value_get_name_size(
	  value,
	  &size,
	  &error ),
	 error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "size",
	 (int) size,
	 0 );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_value_get_name(
	  value,
	  byte_buffer,
	  64,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_value_get_utf8_name_size(
	  value,
	  &size,
	  &error ),
	 error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "size",
	 (int) size,
	 0 );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_value_get_utf8_name(
	  value,
	  byte_buffer,
	  64,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_value_get_utf16_name_size(
	  value,
	  &size,
	  &error ),
	 error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "size",
	 (int) size,
	 0 );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_value_get_utf16_name(
	  value,
	  utf16_buffer,
	  64,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_value_get_value_type(
	  value,
	  &value_32bit,
	  &error ),
	 error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "value_32bit",
	 (int) value_32bit,
	 0 );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_value_get_value_data_size(
	  value,
	  &size,
	  &error ),
	 error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "size",
	 (int) size,
	 0 );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_value_get_value_data(
	  value,
	  byte_buffer,
	  64,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_value_get_value_32bit(
	  value,
	  &value_32bit,
	  &error ),
	 error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "value_32bit",
	 (int) value_32bit,
	 0 );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_value_get_value_64bit(
	  value,
	  &value_64bit,
	  &error ),
	 error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "value_64bit",
	 (int) value_64bit,
	 0 );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_value_get_value_utf8_string_size(
	  value,
	  &size,
	  &error ),
	 error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "size",
	 (int) size,
	 0 );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_value_get_value_utf8_string(
	  value,
	  byte_buffer,
	  64,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_value_get_value_utf16_string_size(
	  value,
	  &size,
	  &error ),
	 error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "size",
	 (int) size,
	 0 );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_value_get_value_utf16_string(
	  value,
	  utf16_buffer,
	  64,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_value_get_value_binary_data_size(
	  value,
	  &size,
	  &error ),
	 error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "size",
	 (int) size,
	 0 );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_value_get_value_binary_data(
	  value,
	  byte_buffer,
	  64,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 result,
	 libregf_value_get_value_multi_string(
	  value,
	  &multi_string,
	  &error ),
	 error );

	REGF_TEST_ASSERT_IS_NULL(
	 "multi_string",
	 multi_string );

	/* Test the getter functions with pthread_rwlock_unlock failing
	 */
	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_value_is_corrupted(
	  value,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_value_get_offset(
	  value,
	  &offset,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_value_get_name_size(
	  value,
	  &size,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_value_get_name(
	  value,
	  byte_buffer,
	  64,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_value_get_utf8_name_size(
	  value,
	  &size,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_value_get_utf8_name(
	  value,
	  byte_buffer,
	  64,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_value_get_utf16_name_size(
	  value,
	  &size,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_value_get_utf16_name(
	  value,
	  utf16_buffer,
	  64,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_value_get_value_type(
	  value,
	  &value_32bit,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_value_get_value_data_size(
	  value,
	  &size,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_value_get_value_data(
	  value,
	  byte_buffer,
	  64,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_value_get_value_32bit(
	  value,
	  &value_32bit,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_value_get_value_64bit(
	  value,
	  &value_64bit,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_value_get_value_utf8_string_size(
	  value,
	  &size,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_value_get_value_utf8_string(
	  value,
	  byte_buffer,
	  64,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_value_get_value_utf16_string_size(
	  value,
	  &size,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_value_get_value_utf16_string(
	  value,
	  utf16_buffer,
	  64,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_value_get_value_binary_data_size(
	  value,
	  &size,
	  &error ),
	 error );

	REGF_TEST_ASSERT_HOOKED_FAILURE(
	 regf_test_pthread_rwlock_unlock_attempts_before_fail,
	 result,
	 libregf_value_get_value_binary_data(
	  value,
	  byte_buffer,
	  64,
	  &error ),
	 error );

	result = libregf_value_free(
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_free(
	          &root_key,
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
	if( root_key != NULL )
	{
		libregf_key_free(
		 &root_key,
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

#endif /* defined( REGF_TEST_RWLOCK_HOOKS ) */

#if defined( HAVE_REGF_TEST_MEMORY )

/* Opens the file and retrieves the "BigData" value, that is stored in data blocks
 * Returns 1 if successful or -1 on error
 */
int regf_test_value_open_big_data(
     libbfio_handle_t *file_io_handle,
     libregf_file_t **file,
     libregf_key_t **key,
     libregf_value_t **value,
     libcerror_error_t **error )
{
	if( libregf_file_initialize(
	     file,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libregf_file_open_file_io_handle(
	     *file,
	     file_io_handle,
	     LIBREGF_OPEN_READ,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libregf_file_get_key_by_utf8_path(
	     *file,
	     (uint8_t *) "Software",
	     8,
	     key,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libregf_key_get_value_by_utf8_name(
	     *key,
	     (uint8_t *) "BigData",
	     7,
	     value,
	     error ) != 1 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Frees the value and key and closes the file
 * Returns 1 if successful or -1 on error
 */
int regf_test_value_close_big_data(
     libregf_file_t **file,
     libregf_key_t **key,
     libregf_value_t **value,
     libcerror_error_t **error )
{
	if( libregf_value_free(
	     value,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libregf_key_free(
	     key,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libregf_file_free(
	     file,
	     error ) != 1 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Tests the libregf_value getters on data stored in data blocks with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int regf_test_value_memory_errors(
     void )
{
	libbfio_handle_t *file_io_handle     = NULL;
	libregf_file_t *file                 = NULL;
	libregf_key_t *software_key          = NULL;
	libregf_multi_string_t *multi_string = NULL;
	libregf_value_t *value               = NULL;
	uint8_t *hive_data                   = NULL;
	uint8_t *string                      = NULL;
	void *no_object                      = NULL;
	size_t hive_data_size                = 0;
	size_t size                          = 0;
	uint64_t value_64bit                 = 0;
	uint32_t value_32bit                 = 0;
	int test_number                      = 0;
	libcerror_error_t *error             = NULL;
	int result                           = 0;

	string = (uint8_t *) memory_allocate(
	                      40000 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	/* The value type of the "BigData" value, that is stored in data blocks, is changed per getter
	 */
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

	/* Test libregf_value_get_value_utf8_string_size with malloc and memcpy failing
	 */
	hive_data[ 4096 + 0x0890 ] = (uint8_t) LIBREGF_VALUE_TYPE_STRING;

	result = regf_test_value_open_big_data(
	          file_io_handle,
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_malloc_attempts_before_fail,
	 test_number,
	 result,
	 libregf_value_get_value_utf8_string_size(
	  value,
	  &size,
	  &error ),
	 no_object,
	 error );

	result = regf_test_value_close_big_data(
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( OPTIMIZATION_DISABLED )

	result = regf_test_value_open_big_data(
	          file_io_handle,
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_memcpy_attempts_before_fail,
	 test_number,
	 result,
	 libregf_value_get_value_utf8_string_size(
	  value,
	  &size,
	  &error ),
	 no_object,
	 error );

	result = regf_test_value_close_big_data(
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( OPTIMIZATION_DISABLED ) */

	/* Test libregf_value_get_value_utf8_string with malloc and memcpy failing
	 */
	result = regf_test_value_open_big_data(
	          file_io_handle,
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_malloc_attempts_before_fail,
	 test_number,
	 result,
	 libregf_value_get_value_utf8_string(
	  value,
	  string,
	  40000,
	  &error ),
	 no_object,
	 error );

	result = regf_test_value_close_big_data(
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( OPTIMIZATION_DISABLED )

	result = regf_test_value_open_big_data(
	          file_io_handle,
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_memcpy_attempts_before_fail,
	 test_number,
	 result,
	 libregf_value_get_value_utf8_string(
	  value,
	  string,
	  40000,
	  &error ),
	 no_object,
	 error );

	result = regf_test_value_close_big_data(
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( OPTIMIZATION_DISABLED ) */

	/* Test libregf_value_get_value_utf16_string_size with malloc and memcpy failing
	 */
	result = regf_test_value_open_big_data(
	          file_io_handle,
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_malloc_attempts_before_fail,
	 test_number,
	 result,
	 libregf_value_get_value_utf16_string_size(
	  value,
	  &size,
	  &error ),
	 no_object,
	 error );

	result = regf_test_value_close_big_data(
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( OPTIMIZATION_DISABLED )

	result = regf_test_value_open_big_data(
	          file_io_handle,
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_memcpy_attempts_before_fail,
	 test_number,
	 result,
	 libregf_value_get_value_utf16_string_size(
	  value,
	  &size,
	  &error ),
	 no_object,
	 error );

	result = regf_test_value_close_big_data(
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( OPTIMIZATION_DISABLED ) */

	/* Test libregf_value_get_value_utf16_string with malloc and memcpy failing
	 */
	result = regf_test_value_open_big_data(
	          file_io_handle,
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_malloc_attempts_before_fail,
	 test_number,
	 result,
	 libregf_value_get_value_utf16_string(
	  value,
	  (uint16_t *) string,
	  20000,
	  &error ),
	 no_object,
	 error );

	result = regf_test_value_close_big_data(
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( OPTIMIZATION_DISABLED )

	result = regf_test_value_open_big_data(
	          file_io_handle,
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_memcpy_attempts_before_fail,
	 test_number,
	 result,
	 libregf_value_get_value_utf16_string(
	  value,
	  (uint16_t *) string,
	  20000,
	  &error ),
	 no_object,
	 error );

	result = regf_test_value_close_big_data(
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( OPTIMIZATION_DISABLED ) */

	/* Test libregf_value_get_value_binary_data with malloc and memcpy failing
	 */
	hive_data[ 4096 + 0x0890 ] = (uint8_t) LIBREGF_VALUE_TYPE_BINARY_DATA;

	result = regf_test_value_open_big_data(
	          file_io_handle,
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_malloc_attempts_before_fail,
	 test_number,
	 result,
	 libregf_value_get_value_binary_data(
	  value,
	  string,
	  40000,
	  &error ),
	 no_object,
	 error );

	result = regf_test_value_close_big_data(
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( OPTIMIZATION_DISABLED )

	result = regf_test_value_open_big_data(
	          file_io_handle,
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_memcpy_attempts_before_fail,
	 test_number,
	 result,
	 libregf_value_get_value_binary_data(
	  value,
	  string,
	  40000,
	  &error ),
	 no_object,
	 error );

	result = regf_test_value_close_big_data(
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( OPTIMIZATION_DISABLED ) */

	/* Test libregf_value_get_value_data with malloc and memcpy failing
	 */
	result = regf_test_value_open_big_data(
	          file_io_handle,
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_malloc_attempts_before_fail,
	 test_number,
	 result,
	 libregf_value_get_value_data(
	  value,
	  string,
	  40000,
	  &error ),
	 no_object,
	 error );

	result = regf_test_value_close_big_data(
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( OPTIMIZATION_DISABLED )

	result = regf_test_value_open_big_data(
	          file_io_handle,
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_memcpy_attempts_before_fail,
	 test_number,
	 result,
	 libregf_value_get_value_data(
	  value,
	  string,
	  40000,
	  &error ),
	 no_object,
	 error );

	result = regf_test_value_close_big_data(
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( OPTIMIZATION_DISABLED ) */

	/* Test libregf_value_get_value_multi_string with malloc, memset and memcpy failing
	 */
	hive_data[ 4096 + 0x0890 ] = (uint8_t) LIBREGF_VALUE_TYPE_MULTI_VALUE_STRING;

	result = regf_test_value_open_big_data(
	          file_io_handle,
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_malloc_attempts_before_fail,
	 test_number,
	 result,
	 libregf_value_get_value_multi_string(
	  value,
	  &multi_string,
	  &error ),
	 multi_string,
	 error );

	result = libregf_multi_string_free(
	          &multi_string,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = regf_test_value_close_big_data(
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = regf_test_value_open_big_data(
	          file_io_handle,
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_memset_attempts_before_fail,
	 test_number,
	 result,
	 libregf_value_get_value_multi_string(
	  value,
	  &multi_string,
	  &error ),
	 multi_string,
	 error );

	result = libregf_multi_string_free(
	          &multi_string,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = regf_test_value_close_big_data(
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( OPTIMIZATION_DISABLED )

	result = regf_test_value_open_big_data(
	          file_io_handle,
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_memcpy_attempts_before_fail,
	 test_number,
	 result,
	 libregf_value_get_value_multi_string(
	  value,
	  &multi_string,
	  &error ),
	 multi_string,
	 error );

	result = libregf_multi_string_free(
	          &multi_string,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = regf_test_value_close_big_data(
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( OPTIMIZATION_DISABLED ) */

	/* Test libregf_value_get_value_32bit with malloc failing
	 */
	hive_data[ 4096 + 0x0890 ] = (uint8_t) LIBREGF_VALUE_TYPE_INTEGER_32BIT_LITTLE_ENDIAN;

	result = regf_test_value_open_big_data(
	          file_io_handle,
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	regf_test_malloc_attempts_before_fail = 0;

	result = libregf_value_get_value_32bit(
	          value,
	          &value_32bit,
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

		libcerror_error_free(
		 &error );
	}
	result = regf_test_value_close_big_data(
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libregf_value_get_value_64bit with malloc failing
	 */
	hive_data[ 4096 + 0x0890 ] = (uint8_t) LIBREGF_VALUE_TYPE_INTEGER_64BIT_LITTLE_ENDIAN;

	result = regf_test_value_open_big_data(
	          file_io_handle,
	          &file,
	          &software_key,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	regf_test_malloc_attempts_before_fail = 0;

	result = libregf_value_get_value_64bit(
	          value,
	          &value_64bit,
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

		libcerror_error_free(
		 &error );
	}
	result = regf_test_value_close_big_data(
	          &file,
	          &software_key,
	          &value,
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
	 string );

	memory_free(
	 hive_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( multi_string != NULL )
	{
		libregf_multi_string_free(
		 &multi_string,
		 NULL );
	}
	if( value != NULL )
	{
		libregf_value_free(
		 &value,
		 NULL );
	}
	if( software_key != NULL )
	{
		libregf_key_free(
		 &software_key,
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
	if( string != NULL )
	{
		memory_free(
		 string );
	}
	if( hive_data != NULL )
	{
		memory_free(
		 hive_data );
	}
	return( 0 );
}

#endif /* defined( HAVE_REGF_TEST_MEMORY ) */

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

/* Tests the libregf_value functions with invalid arguments and missing internal values
 * Returns 1 if successful or 0 if not
 */
int regf_test_value_invalid_state(
     void )
{
	uint8_t data[ 16 ];

	libbfio_handle_t *file_io_handle     = NULL;
	libregf_file_t *file                 = NULL;
	libregf_key_t *key                   = NULL;
	uint8_t *hive_data                   = NULL;
	size_t hive_data_size                = 0;
	libregf_io_handle_t *io_handle       = NULL;
	libregf_multi_string_t *multi_string = NULL;
	libregf_value_item_t *value_item     = NULL;
	libregf_value_t *value               = NULL;
	off64_t offset                       = 0;
	libcerror_error_t *error             = NULL;
	int result                           = 0;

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

	result = libregf_file_get_root_key(
	          file,
	          &key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

	/* Test with invalid arguments
	 */
	result = libregf_value_get_value_data(
	          value,
	          data,
	          (size_t) SSIZE_MAX + 1,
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

	multi_string = (libregf_multi_string_t *) 0x12345678UL;

	result = libregf_value_get_value_multi_string(
	          value,
	          &multi_string,
	          &error );

	multi_string = NULL;

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test with a value without an IO handle or value item
	 */
	io_handle = ( (libregf_internal_value_t *) value )->io_handle;

	( (libregf_internal_value_t *) value )->io_handle = NULL;

	result = libregf_value_get_offset(
	          value,
	          &offset,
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

	( (libregf_internal_value_t *) value )->io_handle = io_handle;

	io_handle = NULL;

	value_item = ( (libregf_internal_value_t *) value )->value_item;

	( (libregf_internal_value_t *) value )->value_item = NULL;

	result = libregf_value_is_corrupted(
	          value,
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

	( (libregf_internal_value_t *) value )->value_item = value_item;

	value_item = NULL;

	result = libregf_value_free(
	          &value,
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
	if( io_handle != NULL )
	{
		( (libregf_internal_value_t *) value )->io_handle = io_handle;
	}
	if( value_item != NULL )
	{
		( (libregf_internal_value_t *) value )->value_item = value_item;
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

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

#if defined( REGF_TEST_RWLOCK_HOOKS )

/* Tests freeing a value and a multi string with pthread_rwlock_destroy failing
 * Returns 1 if successful or 0 if not
 */
int regf_test_value_free_lock_errors(
     void )
{
	libbfio_handle_t *file_io_handle     = NULL;
	libregf_file_t *file                 = NULL;
	libregf_key_t *key                   = NULL;
	uint8_t *hive_data                   = NULL;
	size_t hive_data_size                = 0;
	libregf_multi_string_t *multi_string = NULL;
	libregf_value_t *value               = NULL;
	libcerror_error_t *error             = NULL;
	int result                           = 0;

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

	result = libregf_file_get_root_key(
	          file,
	          &key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libregf_value_free and libregf_multi_string_free with pthread_rwlock_destroy failing
	 */
	result = libregf_key_get_value_by_utf8_name(
	          key,
	          (uint8_t *) "MultiStr",
	          8,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_value_multi_string(
	          value,
	          &multi_string,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	regf_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = libregf_multi_string_free(
	          &multi_string,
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

	regf_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = libregf_value_free(
	          &value,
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
	 "multi_string",
	 multi_string );

	REGF_TEST_ASSERT_IS_NULL(
	 "value",
	 value );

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
	if( multi_string != NULL )
	{
		libregf_multi_string_free(
		 &multi_string,
		 NULL );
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

#endif /* defined( REGF_TEST_RWLOCK_HOOKS ) */

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

/* Tests reading a value with a data block segment cell that is larger than a segment
 * Returns 1 if successful or 0 if not
 */
int regf_test_value_oversized_data_block_segment(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libregf_file_t *file             = NULL;
	libregf_key_t *key               = NULL;
	libregf_value_t *value           = NULL;
	uint8_t *data                    = NULL;
	uint8_t *hive_data               = NULL;
	size_t hive_data_size            = 0;
	size_t data_size                 = 0;
	libcerror_error_t *error         = NULL;
	int result                       = 0;

	hive_data = regf_test_data_generate_hive(
	             &hive_data_size );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "hive_data",
	 hive_data );

	/* Extend the first data block segment cell to the end of the hive bin and use it for both segments
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( hive_data[ 4096 + 0x1050 ] ),
	 0xffffb050UL );

	byte_stream_copy_from_uint32_little_endian(
	 &( hive_data[ 4096 + 0x1040 ] ),
	 0x00001050UL );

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

	result = libregf_file_get_key_by_utf8_path(
	          file,
	          (uint8_t *) "Software",
	          8,
	          &key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_key_get_value_by_utf8_name(
	          key,
	          (uint8_t *) "BigData",
	          7,
	          &value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_is_corrupted(
	          value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libregf_value_get_value_data_size(
	          value,
	          &data_size,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 16400 );

	data = (uint8_t *) memory_allocate(
	                    16400 );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	result = libregf_value_get_value_data(
	          value,
	          data,
	          16400,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The first segment is cut off after 16344 bytes, after which the second segment starts
	 */
	REGF_TEST_ASSERT_EQUAL_INT(
	 "data[ 16343 ]",
	 (int) data[ 16343 ],
	 215 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "data[ 16344 ]",
	 (int) data[ 16344 ],
	 0 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "data[ 16399 ]",
	 (int) data[ 16399 ],
	 55 );

	memory_free(
	 data );

	result = libregf_value_free(
	          &value,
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
	if( data != NULL )
	{
		memory_free(
		 data );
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

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

	REGF_TEST_RUN(
	 "libregf_value_initialize",
	 regf_test_value_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

	REGF_TEST_RUN(
	 "libregf_value_free",
	 regf_test_value_free );

	REGF_TEST_RUN(
	 "libregf_value_getters",
	 regf_test_value_getters );

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

	REGF_TEST_RUN(
	 "libregf_value_internal_errors",
	 regf_test_value_internal_errors );

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

#if defined( REGF_TEST_RWLOCK_HOOKS )

	REGF_TEST_RUN(
	 "libregf_value_lock_errors",
	 regf_test_value_lock_errors );

#endif /* defined( REGF_TEST_RWLOCK_HOOKS ) */

#if defined( HAVE_REGF_TEST_MEMORY )

	REGF_TEST_RUN(
	 "libregf_value_memory_errors",
	 regf_test_value_memory_errors );

#endif /* defined( HAVE_REGF_TEST_MEMORY ) */

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

	REGF_TEST_RUN(
	 "libregf_value_invalid_state",
	 regf_test_value_invalid_state );

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

#if defined( REGF_TEST_RWLOCK_HOOKS )

	REGF_TEST_RUN(
	 "libregf_value_free_lock_errors",
	 regf_test_value_free_lock_errors );

#endif /* defined( REGF_TEST_RWLOCK_HOOKS ) */

#if defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT )

	REGF_TEST_RUN(
	 "libregf_value_oversized_data_block_segment",
	 regf_test_value_oversized_data_block_segment );

#endif /* defined( __GNUC__ ) && !defined( LIBREGF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
