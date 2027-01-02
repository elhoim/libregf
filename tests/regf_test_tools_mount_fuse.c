/*
 * Tools mount_fuse functions test program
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
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_FCNTL_H ) || defined( WINAPI )
#include <fcntl.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "regf_test_data.h"
#include "regf_test_function_hooks.h"
#include "regf_test_libcerror.h"
#include "regf_test_libregf.h"
#include "regf_test_macros.h"
#include "regf_test_memory.h"
#include "regf_test_unused.h"

#include "../regftools/mount_file_entry.h"
#include "../regftools/mount_fuse.h"
#include "../regftools/mount_handle.h"

/* The mount handle used by the mount_fuse functions, defined in regfmount.c
 */
mount_handle_t *regfmount_mount_handle = NULL;

#if ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ )

#if defined( HAVE_LIBFUSE3 )
#define REGF_TEST_FUSE_GETATTR_ARGUMENTS	, NULL
#define REGF_TEST_FUSE_READDIR_ARGUMENTS	, (enum fuse_readdir_flags) 0
#else
#define REGF_TEST_FUSE_GETATTR_ARGUMENTS
#define REGF_TEST_FUSE_READDIR_ARGUMENTS
#endif

/* Makes every hooked call fail, one at a time, until the call makes no more hooked calls
 * Checks that every failure is reported as a negative errno value
 */
#define REGF_TEST_ASSERT_EACH_FUSE_FAILURE( attempts_before_fail, first_test_number, test_number, result, call, directory_entries ) \
	for( test_number = first_test_number; \
	     test_number < 2048; \
	     test_number++ ) \
	{ \
		directory_entries.number_of_entries = 0; \
		attempts_before_fail = test_number; \
		result = call; \
		if( attempts_before_fail != -1 ) \
		{ \
			attempts_before_fail = -1; \
			break; \
		} \
		REGF_TEST_ASSERT_LESS_THAN_INT( \
		 "result", \
		 result, \
		 0 ); \
	} \
	REGF_TEST_ASSERT_EQUAL_INT( \
	 "result", \
	 result, \
	 0 );

typedef struct regf_test_tools_mount_fuse_directory_entries regf_test_tools_mount_fuse_directory_entries_t;

struct regf_test_tools_mount_fuse_directory_entries
{
	char names[ 8 ][ 32 ];

	int number_of_entries;

	/* The number of entries that are accepted before the filler reports failure or -1
	 */
	int number_of_entries_before_fail;
};

/* Fills a directory entry
 * Returns 0 if successful or 1 if the buffer is full
 */
int regf_test_tools_mount_fuse_filler(
     void *buffer,
     const char *name,
     const mount_fuse_stat_t *stat_info REGF_TEST_ATTRIBUTE_UNUSED,
#if defined( HAVE_LIBFUSE3 )
     off_t offset REGF_TEST_ATTRIBUTE_UNUSED,
     enum fuse_fill_dir_flags flags REGF_TEST_ATTRIBUTE_UNUSED )
#else
     off_t offset REGF_TEST_ATTRIBUTE_UNUSED )
#endif
{
	regf_test_tools_mount_fuse_directory_entries_t *directory_entries = NULL;
	size_t name_length                                                = 0;

	REGF_TEST_UNREFERENCED_PARAMETER( stat_info )
	REGF_TEST_UNREFERENCED_PARAMETER( offset )
#if defined( HAVE_LIBFUSE3 )
	REGF_TEST_UNREFERENCED_PARAMETER( flags )
#endif

	directory_entries = (regf_test_tools_mount_fuse_directory_entries_t *) buffer;
	name_length       = narrow_string_length(
	                     name );

	if( ( directory_entries->number_of_entries == directory_entries->number_of_entries_before_fail )
	 || ( directory_entries->number_of_entries >= 8 )
	 || ( name_length >= 32 ) )
	{
		return( 1 );
	}
	memory_copy(
	 directory_entries->names[ directory_entries->number_of_entries ],
	 name,
	 name_length + 1 );

	directory_entries->number_of_entries += 1;

	return( 0 );
}

/* Tests the mount_fuse_set_stat_info and mount_fuse_filldir functions
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_mount_fuse_set_stat_info(
     void )
{
	regf_test_tools_mount_fuse_directory_entries_t directory_entries;
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error = NULL;
	int result               = 0;

	directory_entries.number_of_entries             = 0;
	directory_entries.number_of_entries_before_fail = -1;

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          16,
	          0x41ed,
	          2000000000,
	          3000000000,
	          4000000000,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_size",
	 (int) stat_info.st_size,
	 16 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_mode",
	 (int) stat_info.st_mode,
	 0x41ed );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 2 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_atime",
	 (int) stat_info.st_atime,
	 2 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_ctime",
	 (int) stat_info.st_ctime,
	 3 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_mtime",
	 (int) stat_info.st_mtime,
	 4 );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          16,
	          0x8124,
	          0,
	          0,
	          0,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 1 );

	result = mount_fuse_set_stat_info(
	          NULL,
	          16,
	          0x8124,
	          0,
	          0,
	          0,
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

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          (size64_t) INT64_MAX + 1,
	          0x8124,
	          0,
	          0,
	          0,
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

	result = mount_fuse_filldir(
	          NULL,
	          NULL,
	          "name",
	          &stat_info,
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

	result = mount_fuse_filldir(
	          &directory_entries,
	          &regf_test_tools_mount_fuse_filler,
	          "..",
	          &stat_info,
	          NULL,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "directory_entries.number_of_entries",
	 (int) directory_entries.number_of_entries,
	 1 );

	directory_entries.number_of_entries_before_fail = 1;

	result = mount_fuse_filldir(
	          &directory_entries,
	          &regf_test_tools_mount_fuse_filler,
	          "..",
	          &stat_info,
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

/* Tests the mount_fuse callback functions
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_mount_fuse_callbacks(
     void )
{
	regf_test_tools_mount_fuse_directory_entries_t directory_entries;
	mount_fuse_stat_t stat_info;
	struct fuse_file_info file_info;

	char buffer[ 64 ];

	libcerror_error_t *error       = NULL;
	libregf_key_t *root_key        = NULL;
	libregf_value_t *value         = NULL;
	mount_file_entry_t *file_entry = NULL;
	uint8_t *hive_data             = NULL;
	size_t hive_data_size          = 0;
	int result                     = 0;
	int test_number                = 0;

	directory_entries.number_of_entries             = 0;
	directory_entries.number_of_entries_before_fail = -1;

	file_info.fh = 0;

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "memory_set",
	 memory_set(
	  &file_info,
	  0,
	  sizeof( struct fuse_file_info ) ) );

	hive_data = regf_test_data_generate_hive(
	             &hive_data_size );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "hive_data",
	 hive_data );

	result = regf_test_data_write_file(
	          "regf_test_mount_fuse.dat",
	          hive_data,
	          hive_data_size );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 hive_data );

	hive_data = NULL;

	result = mount_handle_initialize(
	          &regfmount_mount_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          regfmount_mount_handle,
	          "regf_test_mount_fuse.dat",
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test mount_fuse_getattr
	 */
	result = mount_fuse_getattr(
	          "/",
	          &stat_info REGF_TEST_FUSE_GETATTR_ARGUMENTS );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_mode & 0x4000",
	 (int) ( stat_info.st_mode & 0x4000 ),
	 0x4000 );

	result = mount_fuse_getattr(
	          "/Software/(values)",
	          &stat_info REGF_TEST_FUSE_GETATTR_ARGUMENTS );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_mode & 0x4000",
	 (int) ( stat_info.st_mode & 0x4000 ),
	 0x4000 );

	result = mount_fuse_getattr(
	          "/NonExistent",
	          &stat_info REGF_TEST_FUSE_GETATTR_ARGUMENTS );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_getattr(
	          NULL,
	          &stat_info REGF_TEST_FUSE_GETATTR_ARGUMENTS );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_getattr(
	          "/",
	          NULL REGF_TEST_FUSE_GETATTR_ARGUMENTS );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_getattr(
	          "",
	          &stat_info REGF_TEST_FUSE_GETATTR_ARGUMENTS );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	/* Test mount_fuse_opendir and mount_fuse_readdir
	 */
	result = mount_fuse_opendir(
	          "/System",
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/System",
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_readdir(
	          "/System",
	          &directory_entries,
	          &regf_test_tools_mount_fuse_filler,
	          0,
	          &file_info REGF_TEST_FUSE_READDIR_ARGUMENTS );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "directory_entries.number_of_entries",
	 (int) directory_entries.number_of_entries,
	 3 );

	result = narrow_string_compare(
	          directory_entries.names[ 0 ],
	          ".",
	          2 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 0 );

	result = narrow_string_compare(
	          directory_entries.names[ 1 ],
	          "..",
	          3 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 0 );

	result = narrow_string_compare(
	          directory_entries.names[ 2 ],
	          "LeafKey",
	          8 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test mount_fuse_readdir with the filler failing on every entry
	 */
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		directory_entries.number_of_entries             = 0;
		directory_entries.number_of_entries_before_fail = test_number;

		result = mount_fuse_readdir(
		          "/System",
		          &directory_entries,
		          &regf_test_tools_mount_fuse_filler,
		          0,
		          &file_info REGF_TEST_FUSE_READDIR_ARGUMENTS );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "directory_entries.number_of_entries",
		 directory_entries.number_of_entries,
		 test_number );
	}
	directory_entries.number_of_entries_before_fail = -1;

#if defined( HAVE_REGF_TEST_MEMORY )

	/* Test mount_fuse_readdir with the first malloc failing, which reports errno
	 */
	directory_entries.number_of_entries = 0;

	errno = ENOMEM;

	regf_test_malloc_attempts_before_fail = 0;

	result = mount_fuse_readdir(
	          "/System",
	          &directory_entries,
	          &regf_test_tools_mount_fuse_filler,
	          0,
	          &file_info REGF_TEST_FUSE_READDIR_ARGUMENTS );

	if( regf_test_malloc_attempts_before_fail != -1 )
	{
		regf_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		REGF_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "directory_entries.number_of_entries",
		 directory_entries.number_of_entries,
		 0 );
	}
	/* Test mount_fuse_readdir with the other malloc calls and memset failing
	 */
	REGF_TEST_ASSERT_EACH_FUSE_FAILURE(
	 regf_test_malloc_attempts_before_fail,
	 1,
	 test_number,
	 result,
	 mount_fuse_readdir(
	  "/System",
	  &directory_entries,
	  &regf_test_tools_mount_fuse_filler,
	  0,
	  &file_info REGF_TEST_FUSE_READDIR_ARGUMENTS ),
	 directory_entries );

	REGF_TEST_ASSERT_EACH_FUSE_FAILURE(
	 regf_test_memset_attempts_before_fail,
	 0,
	 test_number,
	 result,
	 mount_fuse_readdir(
	  "/System",
	  &directory_entries,
	  &regf_test_tools_mount_fuse_filler,
	  0,
	  &file_info REGF_TEST_FUSE_READDIR_ARGUMENTS ),
	 directory_entries );

#endif /* defined( HAVE_REGF_TEST_MEMORY ) */

	result = mount_fuse_readdir(
	          NULL,
	          &directory_entries,
	          &regf_test_tools_mount_fuse_filler,
	          0,
	          &file_info REGF_TEST_FUSE_READDIR_ARGUMENTS );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_readdir(
	          "/System",
	          &directory_entries,
	          &regf_test_tools_mount_fuse_filler,
	          0,
	          NULL REGF_TEST_FUSE_READDIR_ARGUMENTS );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "file_info.fh",
	 (int) ( file_info.fh != 0 ),
	 0 );

	result = mount_fuse_readdir(
	          "/System",
	          &directory_entries,
	          &regf_test_tools_mount_fuse_filler,
	          0,
	          &file_info REGF_TEST_FUSE_READDIR_ARGUMENTS );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_releasedir(
	          NULL,
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          NULL );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          NULL,
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          NULL );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/NonExistent",
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	/* Test mount_fuse_readdir of a values directory
	 */
	result = mount_fuse_opendir(
	          "/Software/(values)",
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	directory_entries.number_of_entries = 0;

	result = mount_fuse_readdir(
	          "/Software/(values)",
	          &directory_entries,
	          &regf_test_tools_mount_fuse_filler,
	          0,
	          &file_info REGF_TEST_FUSE_READDIR_ARGUMENTS );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "directory_entries.number_of_entries",
	 directory_entries.number_of_entries,
	 4 );

	result = narrow_string_compare(
	          directory_entries.names[ 2 ],
	          "BigData",
	          8 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          directory_entries.names[ 3 ],
	          "UVal",
	          5 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_releasedir(
	          "/Software/(values)",
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test mount_fuse_open and mount_fuse_release
	 */
	file_info.flags = O_WRONLY;

	result = mount_fuse_open(
	          "/System",
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EACCES );

	file_info.flags = O_RDONLY;

	result = mount_fuse_open(
	          "/System",
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_open(
	          "/System",
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/System",
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "file_info.fh",
	 (int) ( file_info.fh != 0 ),
	 0 );

	/* Test mount_fuse_read and mount_fuse_release with the file entry of a value
	 */
	result = libregf_file_get_root_key(
	          regfmount_mount_handle->file_system->regf_file,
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

	result = libregf_key_free(
	          &root_key,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_initialize(
	          &file_entry,
	          regfmount_mount_handle->file_system,
	          "StrVal",
	          6,
	          MOUNT_FILE_ENTRY_TYPE_VALUE,
	          NULL,
	          value,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	value = NULL;

	file_info.fh = (uint64_t) (intptr_t) file_entry;
	file_entry   = NULL;

	result = mount_fuse_read(
	          "/(values)/StrVal",
	          buffer,
	          64,
	          0,
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 12 );

	result = memory_compare(
	          buffer,
	          "H\0e\0l\0l\0o\0\0",
	          12 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_read(
	          "/(values)/StrVal",
	          buffer,
	          4,
	          2,
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 4 );

	result = mount_fuse_read(
	          "/(values)/StrVal",
	          buffer,
	          64,
	          -1,
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_read(
	          NULL,
	          buffer,
	          64,
	          0,
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/(values)/StrVal",
	          buffer,
	          (size_t) INT_MAX + 1,
	          0,
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/(values)/StrVal",
	          buffer,
	          64,
	          0,
	          NULL );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/(values)/StrVal",
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "file_info.fh",
	 (int) ( file_info.fh != 0 ),
	 0 );

	result = mount_fuse_read(
	          "/(values)/StrVal",
	          buffer,
	          64,
	          0,
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/(values)/StrVal",
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_release(
	          NULL,
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/",
	          NULL );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          NULL,
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/",
	          NULL );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/NonExistent",
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

#if defined( HAVE_REGF_TEST_MEMORY )

	/* Test mount_fuse_getattr with malloc failing
	 */
	REGF_TEST_ASSERT_EACH_FUSE_FAILURE(
	 regf_test_malloc_attempts_before_fail,
	 0,
	 test_number,
	 result,
	 mount_fuse_getattr(
	  "/System",
	  &stat_info REGF_TEST_FUSE_GETATTR_ARGUMENTS ),
	 directory_entries );

#endif /* defined( HAVE_REGF_TEST_MEMORY ) */

	/* Test mount_fuse_destroy
	 */
	mount_fuse_destroy(
	 NULL );

	REGF_TEST_ASSERT_IS_NULL(
	 "regfmount_mount_handle",
	 regfmount_mount_handle );

	mount_fuse_destroy(
	 NULL );

	remove(
	 "regf_test_mount_fuse.dat" );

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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_info.fh != 0 )
	{
		mount_file_entry_free(
		 (mount_file_entry_t **) &( file_info.fh ),
		 NULL );
	}
	if( regfmount_mount_handle != NULL )
	{
		mount_handle_close(
		 regfmount_mount_handle,
		 NULL );

		mount_handle_free(
		 &regfmount_mount_handle,
		 NULL );
	}
	if( hive_data != NULL )
	{
		memory_free(
		 hive_data );
	}
	remove(
	 "regf_test_mount_fuse.dat" );

	return( 0 );
}

#endif /* ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ ) */

#if ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ ) && defined( REGF_TEST_RWLOCK_HOOKS ) && defined( HAVE_REGF_TEST_MEMORY )

/* Tests the mount_fuse functions with failing locks and file entries that cannot be queried
 * Returns 1 if successful or 0 if not
 */
int regf_test_tools_mount_fuse_failures(
     void )
{
	regf_test_tools_mount_fuse_directory_entries_t directory_entries;
	mount_fuse_stat_t stat_info;
	struct fuse_file_info file_info;

	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_system_t *file_system = NULL;
	uint8_t *hive_data               = NULL;
	void *no_object                  = NULL;
	size_t hive_data_size            = 0;
	int result                       = 0;
	int test_number                  = 0;

	directory_entries.number_of_entries             = 0;
	directory_entries.number_of_entries_before_fail = -1;

	file_info.fh = 0;

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "memory_set",
	 memory_set(
	  &file_info,
	  0,
	  sizeof( struct fuse_file_info ) ) );

	hive_data = regf_test_data_generate_hive(
	             &hive_data_size );

	REGF_TEST_ASSERT_IS_NOT_NULL(
	 "hive_data",
	 hive_data );

	result = regf_test_data_write_file(
	          "regf_test_mount_fuse_failures.dat",
	          hive_data,
	          hive_data_size );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 hive_data );

	hive_data = NULL;

	result = mount_handle_initialize(
	          &regfmount_mount_handle,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          regfmount_mount_handle,
	          "regf_test_mount_fuse_failures.dat",
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test mount_fuse_getattr with failing locks
	 */
	REGF_TEST_ASSERT_EACH_FUSE_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 0,
	 test_number,
	 result,
	 mount_fuse_getattr(
	  "/System",
	  &stat_info REGF_TEST_FUSE_GETATTR_ARGUMENTS ),
	 directory_entries );

	REGF_TEST_ASSERT_EACH_FUSE_FAILURE(
	 regf_test_pthread_rwlock_destroy_attempts_before_fail,
	 0,
	 test_number,
	 result,
	 mount_fuse_getattr(
	  "/System",
	  &stat_info REGF_TEST_FUSE_GETATTR_ARGUMENTS ),
	 directory_entries );

	/* Test mount_fuse_readdir of /System with failing locks
	 */
	result = mount_fuse_opendir(
	          "/System",
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	REGF_TEST_ASSERT_EACH_FUSE_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 0,
	 test_number,
	 result,
	 mount_fuse_readdir(
	  "/System",
	  &directory_entries,
	  &regf_test_tools_mount_fuse_filler,
	  0,
	  &file_info REGF_TEST_FUSE_READDIR_ARGUMENTS ),
	 directory_entries );

	REGF_TEST_ASSERT_EACH_FUSE_FAILURE(
	 regf_test_pthread_rwlock_destroy_attempts_before_fail,
	 0,
	 test_number,
	 result,
	 mount_fuse_readdir(
	  "/System",
	  &directory_entries,
	  &regf_test_tools_mount_fuse_filler,
	  0,
	  &file_info REGF_TEST_FUSE_READDIR_ARGUMENTS ),
	 directory_entries );

	result = mount_fuse_releasedir(
	          "/System",
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test mount_fuse_readdir of /Software/(values) with failing locks
	 */
	result = mount_fuse_opendir(
	          "/Software/(values)",
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	REGF_TEST_ASSERT_EACH_FUSE_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 0,
	 test_number,
	 result,
	 mount_fuse_readdir(
	  "/Software/(values)",
	  &directory_entries,
	  &regf_test_tools_mount_fuse_filler,
	  0,
	  &file_info REGF_TEST_FUSE_READDIR_ARGUMENTS ),
	 directory_entries );

	REGF_TEST_ASSERT_EACH_FUSE_FAILURE(
	 regf_test_pthread_rwlock_destroy_attempts_before_fail,
	 0,
	 test_number,
	 result,
	 mount_fuse_readdir(
	  "/Software/(values)",
	  &directory_entries,
	  &regf_test_tools_mount_fuse_filler,
	  0,
	  &file_info REGF_TEST_FUSE_READDIR_ARGUMENTS ),
	 directory_entries );

	result = mount_fuse_releasedir(
	          "/Software/(values)",
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test mount_fuse_releasedir and mount_fuse_release with freeing the key failing
	 */
	result = mount_fuse_opendir(
	          "/System",
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	regf_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = mount_fuse_releasedir(
	          "/System",
	          &file_info );

	if( regf_test_pthread_rwlock_destroy_attempts_before_fail != -1 )
	{
		regf_test_pthread_rwlock_destroy_attempts_before_fail = -1;
	}
	else
	{
		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -ENOENT );
	}
	result = mount_fuse_opendir(
	          "/System",
	          &file_info );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	regf_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = mount_fuse_release(
	          "/System",
	          &file_info );

	if( regf_test_pthread_rwlock_destroy_attempts_before_fail != -1 )
	{
		regf_test_pthread_rwlock_destroy_attempts_before_fail = -1;
	}
	else
	{
		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -ENOENT );
	}
	/* Test mount_fuse_filldir with a file entry that cannot be queried
	 */
	result = mount_handle_get_file_entry_by_path(
	          regfmount_mount_handle,
	          "/System",
	          &file_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	REGF_TEST_ASSERT_EACH_FAILURE(
	 regf_test_pthread_rwlock_lock_attempts_before_fail,
	 test_number,
	 result,
	 mount_fuse_filldir(
	  &directory_entries,
	  &regf_test_tools_mount_fuse_filler,
	  "System",
	  &stat_info,
	  file_entry,
	  &error ),
	 no_object,
	 error );

	file_entry->value_data_size = (size64_t) INT64_MAX + 1;

	result = mount_fuse_filldir(
	          &directory_entries,
	          &regf_test_tools_mount_fuse_filler,
	          "System",
	          &stat_info,
	          file_entry,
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

	file_entry->value_data_size = 0;

	file_system = file_entry->file_system;

	file_entry->file_system = NULL;

	result = mount_fuse_filldir(
	          &directory_entries,
	          &regf_test_tools_mount_fuse_filler,
	          "System",
	          &stat_info,
	          file_entry,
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

	file_entry->file_system = file_system;

	file_system = NULL;

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	REGF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test mount_fuse_destroy with closing the mount handle failing
	 */
	regf_test_pthread_rwlock_lock_attempts_before_fail = 0;

	mount_fuse_destroy(
	 NULL );

	if( regf_test_pthread_rwlock_lock_attempts_before_fail != -1 )
	{
		regf_test_pthread_rwlock_lock_attempts_before_fail = -1;
	}
	else
	{
		REGF_TEST_ASSERT_IS_NOT_NULL(
		 "regfmount_mount_handle",
		 regfmount_mount_handle );

		result = mount_handle_free(
		          &regfmount_mount_handle,
		          &error );

		REGF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	remove(
	 "regf_test_mount_fuse_failures.dat" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_system != NULL )
	{
		file_entry->file_system = file_system;
	}
	if( file_info.fh != 0 )
	{
		mount_file_entry_free(
		 (mount_file_entry_t **) &( file_info.fh ),
		 NULL );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( regfmount_mount_handle != NULL )
	{
		mount_handle_close(
		 regfmount_mount_handle,
		 NULL );

		mount_handle_free(
		 &regfmount_mount_handle,
		 NULL );
	}
	if( hive_data != NULL )
	{
		memory_free(
		 hive_data );
	}
	remove(
	 "regf_test_mount_fuse_failures.dat" );

	return( 0 );
}

#endif /* ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ ) && defined( REGF_TEST_RWLOCK_HOOKS ) && defined( HAVE_REGF_TEST_MEMORY ) */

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

#if ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ )

	REGF_TEST_RUN(
	 "mount_fuse_set_stat_info",
	 regf_test_tools_mount_fuse_set_stat_info );

	REGF_TEST_RUN(
	 "mount_fuse_callbacks",
	 regf_test_tools_mount_fuse_callbacks );

#endif /* ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ ) */

#if ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ ) && defined( REGF_TEST_RWLOCK_HOOKS ) && defined( HAVE_REGF_TEST_MEMORY )

	REGF_TEST_RUN(
	 "mount_fuse_failures",
	 regf_test_tools_mount_fuse_failures );

#endif /* ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ ) && defined( REGF_TEST_RWLOCK_HOOKS ) && defined( HAVE_REGF_TEST_MEMORY ) */

	return( EXIT_SUCCESS );

#if ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ )

on_error:
	return( EXIT_FAILURE );

#endif /* ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ ) */
}
