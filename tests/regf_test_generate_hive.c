/*
 * Writes the synthetic hives used by the tools tests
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "regf_test_data.h"
#include "regf_test_unused.h"

/* The main program
 * Writes synthetic_hive.dat and damaged_hive.dat into the current working directory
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
	uint8_t *data    = NULL;
	size_t data_size = 0;

	REGF_TEST_UNREFERENCED_PARAMETER( argc )
	REGF_TEST_UNREFERENCED_PARAMETER( argv )

	data = regf_test_data_generate_hive(
	        &data_size );

	if( data == NULL )
	{
		goto on_error;
	}
	if( regf_test_data_write_file(
	     "synthetic_hive.dat",
	     data,
	     data_size ) != 1 )
	{
		goto on_error;
	}
	/* Damage the "System" key by giving its UTF-16 name an odd size
	 */
	data[ 4096 + 0x03cc ] = 11;

	if( regf_test_data_write_file(
	     "damaged_hive.dat",
	     data,
	     data_size ) != 1 )
	{
		goto on_error;
	}
	memory_free(
	 data );

	return( EXIT_SUCCESS );

on_error:
	fprintf(
	 stderr,
	 "Unable to write synthetic hives.\n" );

	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( EXIT_FAILURE );
}
