/*
 * Common output functions for the regftools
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

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "regftools_i18n.h"
#include "regftools_libbfio.h"
#include "regftools_libcerror.h"
#include "regftools_libclocale.h"
#include "regftools_libcnotify.h"
#include "regftools_libfdata.h"
#include "regftools_libfdatetime.h"
#include "regftools_libfwnt.h"
#include "regftools_libregf.h"
#include "regftools_libuna.h"
#include "regftools_output.h"

/* Initializes output settings
 *
 * The standard IO mode applies to stdout, stderr is always unbuffered. Note that
 * stdout must be flushed before writing to stderr to preserve the order of the output
 *
 * Returns 1 if successful or -1 on error
 */
int regftools_output_initialize(
     int stdio_mode,
     libcerror_error_t **error )
{
	static char *function = "regftools_output_initialize";

	if( ( stdio_mode != _IOFBF )
	 && ( stdio_mode != _IOLBF )
	 && ( stdio_mode != _IONBF ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_UNSUPPORTED_VALUE,
		 "%s: unsupported standard IO mode.",
		 function );

		return( -1 );
	}
#if defined( HAVE_DEBUG_OUTPUT )
	/* Debug output is written to stderr in between the output of the tool
	 */
	stdio_mode = _IONBF;

#else
	/* Output to a terminal should appear at once
	 */
#if defined( WINAPI ) && !defined( __CYGWIN__ )
	if( _isatty(
	     _fileno(
	      stdout ) ) != 0 )
#else
	if( isatty(
	     fileno(
	      stdout ) ) != 0 )
#endif
	{
		stdio_mode = _IONBF;
	}
#endif /* defined( HAVE_DEBUG_OUTPUT ) */

#if !defined( __BORLANDC__ )
	/* The size is ignored for unbuffered output, otherwise it must be 2 or more on Windows
	 */
	if( setvbuf(
	     stdout,
	     NULL,
	     stdio_mode,
	     4096 ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set IO mode of stdout.",
		 function );

		return( -1 );
	}
	if( setvbuf(
	     stderr,
	     NULL,
	     _IONBF,
	     0 ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set IO mode of stderr.",
		 function );

		return( -1 );
	}
#endif /* !defined( __BORLANDC__ ) */

	return( 1 );
}

/* Prints the copyright information
 */
void regftools_output_copyright_fprint(
      FILE *stream )
{
	if( stream == NULL )
	{
		return;
	}
	fprintf(
	 stream,
	 _( "Copyright (C) 2009-2026, %s.\n" ),
	 _( "Joachim Metz" ) );

	fprintf(
	 stream,
	 _( "This is free software; see the source for copying conditions. There is NO\n"
	    "warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.\n" ) );

	fprintf(
	 stream,
	 _( "Report issues via: %s\n" ),
	 PACKAGE_BUGREPORT );
}

/* Prints the version information
 */
void regftools_output_version_fprint(
      FILE *stream,
      const char *program )
{
	if( stream == NULL )
	{
		return;
	}
	if( program == NULL )
	{
		return;
	}
        fprintf(
	 stream,
	 "%s %s\n\n",
         program,
	 LIBREGF_VERSION_STRING );

	fflush(
	 stream );
}

/* Prints the detailed version information
 */
void regftools_output_version_detailed_fprint(
      FILE *stream,
      const char *program )
{
	if( stream == NULL )
	{
		return;
	}
	if( program == NULL )
	{
		return;
	}
        fprintf(
	 stream,
	 "%s %s (libregf %s",
         program,
	 LIBREGF_VERSION_STRING,
	 LIBREGF_VERSION_STRING );

	fprintf(
	 stream,
	 ", libuna %s",
	 LIBUNA_VERSION_STRING );

	fprintf(
	 stream,
	 ", libbfio %s",
	 LIBBFIO_VERSION_STRING );

	fprintf(
	 stream,
	 ", libfdata %s",
	 LIBFDATA_VERSION_STRING );

	fprintf(
	 stream,
	 ", libfdatetime %s",
	 LIBFDATETIME_VERSION_STRING );

	fprintf(
	 stream,
	 ", libfwnt %s",
	 LIBFWNT_VERSION_STRING );

        fprintf(
	 stream,
	 ")\n\n" );
}

