/*
 * Function hooks for testing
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
#include <types.h>

#if defined( HAVE_SIGNAL_H )
#include <signal.h>
#endif

#if defined( HAVE_STDIO_H )
#include <stdio.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define REGF_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>
#include <stdarg.h>

#if defined( REGF_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef REGF_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#if defined( HAVE_MULTI_THREAD_SUPPORT ) && !defined( WINAPI ) && defined( HAVE_PTHREAD_H )
#include <errno.h>
#include <pthread.h>
#endif

#include "regf_test_function_hooks.h"

#if defined( REGF_TEST_FUNCTION_HOOKS )

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )

static int (*regf_test_real_vfprintf)( FILE *, const char *, va_list ) = NULL;
int regf_test_fprintf_attempts_before_fail                             = -1;

/* Custom fprintf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the number of characters printed or -1 on error
 */
int fprintf(
     FILE *stream,
     const char *format,
     ... )
{
	va_list argument_list;

	int result = 0;

	if( regf_test_real_vfprintf == NULL )
	{
		regf_test_real_vfprintf = dlsym(
		                           RTLD_NEXT,
		                           "vfprintf" );

		if( regf_test_real_vfprintf == NULL )
		{
			return( -1 );
		}
	}
	if( regf_test_fprintf_attempts_before_fail == 0 )
	{
		regf_test_fprintf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( regf_test_fprintf_attempts_before_fail > 0 )
	{
		regf_test_fprintf_attempts_before_fail--;
	}
	va_start(
	 argument_list,
	 format );

	result = regf_test_real_vfprintf(
	          stream,
	          format,
	          argument_list );

	va_end(
	 argument_list );

	return( result );
}

static int (*regf_test_real_fclose)( FILE * ) = NULL;
int regf_test_fclose_attempts_before_fail     = -1;

/* Custom fclose for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or EOF on error
 */
int fclose(
     FILE *stream )
{
	if( regf_test_real_fclose == NULL )
	{
		regf_test_real_fclose = dlsym(
		                         RTLD_NEXT,
		                         "fclose" );

		if( regf_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( regf_test_fclose_attempts_before_fail == 0 )
	{
		regf_test_fclose_attempts_before_fail = -1;

		return( EOF );
	}
	else if( regf_test_fclose_attempts_before_fail > 0 )
	{
		regf_test_fclose_attempts_before_fail--;
	}
	return( regf_test_real_fclose(
	         stream ) );
}

#if defined( HAVE_SIGNAL_H )

/* The type of a signal handler function
 */
typedef void (*regf_test_sighandler_t)( int );

static regf_test_sighandler_t (*regf_test_real_signal)( int, regf_test_sighandler_t ) = NULL;
int regf_test_signal_attempts_before_fail                                             = -1;

/* Custom signal for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the previous handler on success or SIG_ERR on error
 */
regf_test_sighandler_t signal(
                        int signum,
                        regf_test_sighandler_t handler )
{
	if( regf_test_real_signal == NULL )
	{
		regf_test_real_signal = dlsym(
		                         RTLD_NEXT,
		                         "signal" );

		if( regf_test_real_signal == NULL )
		{
			return( SIG_ERR );
		}
	}
	if( regf_test_signal_attempts_before_fail == 0 )
	{
		regf_test_signal_attempts_before_fail = -1;

		return( SIG_ERR );
	}
	else if( regf_test_signal_attempts_before_fail > 0 )
	{
		regf_test_signal_attempts_before_fail--;
	}
	return( regf_test_real_signal(
	         signum,
	         handler ) );
}

#endif /* defined( HAVE_SIGNAL_H ) */

#if defined( REGF_TEST_RWLOCK_HOOKS )

static int (*regf_test_real_pthread_rwlock_destroy)( pthread_rwlock_t * )                           = NULL;
static int (*regf_test_real_pthread_rwlock_init)( pthread_rwlock_t *, const pthread_rwlockattr_t * ) = NULL;
static int (*regf_test_real_pthread_rwlock_rdlock)( pthread_rwlock_t * )                            = NULL;
static int (*regf_test_real_pthread_rwlock_wrlock)( pthread_rwlock_t * )                            = NULL;
static int (*regf_test_real_pthread_rwlock_unlock)( pthread_rwlock_t * )                            = NULL;
int regf_test_pthread_rwlock_destroy_attempts_before_fail                                           = -1;
int regf_test_pthread_rwlock_init_attempts_before_fail                                              = -1;
int regf_test_pthread_rwlock_lock_attempts_before_fail                                              = -1;
int regf_test_pthread_rwlock_unlock_attempts_before_fail                                            = -1;

/* Custom pthread_rwlock_destroy for testing function error cases
 * The lock is destroyed also when a failure is reported
 * Returns 0 on success or an error number
 */
int pthread_rwlock_destroy(
     pthread_rwlock_t *read_write_lock )
{
	int result = 0;

	if( regf_test_real_pthread_rwlock_destroy == NULL )
	{
		regf_test_real_pthread_rwlock_destroy = dlsym(
		                                         RTLD_NEXT,
		                                         "pthread_rwlock_destroy" );

		if( regf_test_real_pthread_rwlock_destroy == NULL )
		{
			return( EINVAL );
		}
	}
	result = regf_test_real_pthread_rwlock_destroy(
	          read_write_lock );

	if( regf_test_pthread_rwlock_destroy_attempts_before_fail == 0 )
	{
		regf_test_pthread_rwlock_destroy_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( regf_test_pthread_rwlock_destroy_attempts_before_fail > 0 )
	{
		regf_test_pthread_rwlock_destroy_attempts_before_fail--;
	}
	return( result );
}

/* Custom pthread_rwlock_init for testing function error cases
 * Returns 0 on success or an error number
 */
int pthread_rwlock_init(
     pthread_rwlock_t *read_write_lock,
     const pthread_rwlockattr_t *attributes )
{
	if( regf_test_real_pthread_rwlock_init == NULL )
	{
		regf_test_real_pthread_rwlock_init = dlsym(
		                                      RTLD_NEXT,
		                                      "pthread_rwlock_init" );

		if( regf_test_real_pthread_rwlock_init == NULL )
		{
			return( EINVAL );
		}
	}
	if( regf_test_pthread_rwlock_init_attempts_before_fail == 0 )
	{
		regf_test_pthread_rwlock_init_attempts_before_fail = -1;

		return( EAGAIN );
	}
	else if( regf_test_pthread_rwlock_init_attempts_before_fail > 0 )
	{
		regf_test_pthread_rwlock_init_attempts_before_fail--;
	}
	return( regf_test_real_pthread_rwlock_init(
	         read_write_lock,
	         attributes ) );
}

/* Custom pthread_rwlock_rdlock for testing function error cases
 * Returns 0 on success or an error number
 */
int pthread_rwlock_rdlock(
     pthread_rwlock_t *read_write_lock )
{
	if( regf_test_real_pthread_rwlock_rdlock == NULL )
	{
		regf_test_real_pthread_rwlock_rdlock = dlsym(
		                                       RTLD_NEXT,
		                                       "pthread_rwlock_rdlock" );

		if( regf_test_real_pthread_rwlock_rdlock == NULL )
		{
			return( EINVAL );
		}
	}
	if( regf_test_pthread_rwlock_lock_attempts_before_fail == 0 )
	{
		regf_test_pthread_rwlock_lock_attempts_before_fail = -1;

		return( EINVAL );
	}
	else if( regf_test_pthread_rwlock_lock_attempts_before_fail > 0 )
	{
		regf_test_pthread_rwlock_lock_attempts_before_fail--;
	}
	return( regf_test_real_pthread_rwlock_rdlock(
	         read_write_lock ) );
}

/* Custom pthread_rwlock_wrlock for testing function error cases
 * Returns 0 on success or an error number
 */
int pthread_rwlock_wrlock(
     pthread_rwlock_t *read_write_lock )
{
	if( regf_test_real_pthread_rwlock_wrlock == NULL )
	{
		regf_test_real_pthread_rwlock_wrlock = dlsym(
		                                       RTLD_NEXT,
		                                       "pthread_rwlock_wrlock" );

		if( regf_test_real_pthread_rwlock_wrlock == NULL )
		{
			return( EINVAL );
		}
	}
	if( regf_test_pthread_rwlock_lock_attempts_before_fail == 0 )
	{
		regf_test_pthread_rwlock_lock_attempts_before_fail = -1;

		return( EINVAL );
	}
	else if( regf_test_pthread_rwlock_lock_attempts_before_fail > 0 )
	{
		regf_test_pthread_rwlock_lock_attempts_before_fail--;
	}
	return( regf_test_real_pthread_rwlock_wrlock(
	         read_write_lock ) );
}

/* Custom pthread_rwlock_unlock for testing function error cases
 * The lock is released also when a failure is reported, so that it can be used again
 * Returns 0 on success or an error number
 */
int pthread_rwlock_unlock(
     pthread_rwlock_t *read_write_lock )
{
	int result = 0;

	if( regf_test_real_pthread_rwlock_unlock == NULL )
	{
		regf_test_real_pthread_rwlock_unlock = dlsym(
		                                        RTLD_NEXT,
		                                        "pthread_rwlock_unlock" );

		if( regf_test_real_pthread_rwlock_unlock == NULL )
		{
			return( EINVAL );
		}
	}
	result = regf_test_real_pthread_rwlock_unlock(
	          read_write_lock );

	if( regf_test_pthread_rwlock_unlock_attempts_before_fail == 0 )
	{
		regf_test_pthread_rwlock_unlock_attempts_before_fail = -1;

		return( EINVAL );
	}
	else if( regf_test_pthread_rwlock_unlock_attempts_before_fail > 0 )
	{
		regf_test_pthread_rwlock_unlock_attempts_before_fail--;
	}
	return( result );
}

#endif /* defined( REGF_TEST_RWLOCK_HOOKS ) */
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */
#endif /* defined( REGF_TEST_FUNCTION_HOOKS ) */
