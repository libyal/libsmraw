/*
 * Library io_handle type test program
 *
 * Copyright (C) 2010-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "smraw_test_libbfio.h"
#include "smraw_test_libcerror.h"
#include "smraw_test_libsmraw.h"
#include "smraw_test_macros.h"
#include "smraw_test_memory.h"
#include "smraw_test_unused.h"

#include "../libsmraw/libsmraw_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBSMRAW_DLL_IMPORT )

/* Tests the libsmraw_io_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_io_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libsmraw_io_handle_t *io_handle = NULL;
	int result                      = 0;

#if defined( HAVE_SMRAW_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libsmraw_io_handle_initialize(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_free(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libsmraw_io_handle_initialize(
	          NULL,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	io_handle = (libsmraw_io_handle_t *) 0x12345678UL;

	result = libsmraw_io_handle_initialize(
	          &io_handle,
	          &error );

	io_handle = NULL;

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_SMRAW_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libsmraw_io_handle_initialize with malloc failing
		 */
		smraw_test_malloc_attempts_before_fail = test_number;

		result = libsmraw_io_handle_initialize(
		          &io_handle,
		          &error );

		if( smraw_test_malloc_attempts_before_fail != -1 )
		{
			smraw_test_malloc_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libsmraw_io_handle_free(
				 &io_handle,
				 NULL );
			}
		}
		else
		{
			SMRAW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			SMRAW_TEST_ASSERT_IS_NULL(
			 "io_handle",
			 io_handle );

			SMRAW_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libsmraw_io_handle_initialize with memset failing
		 */
		smraw_test_memset_attempts_before_fail = test_number;

		result = libsmraw_io_handle_initialize(
		          &io_handle,
		          &error );

		if( smraw_test_memset_attempts_before_fail != -1 )
		{
			smraw_test_memset_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libsmraw_io_handle_free(
				 &io_handle,
				 NULL );
			}
		}
		else
		{
			SMRAW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			SMRAW_TEST_ASSERT_IS_NULL(
			 "io_handle",
			 io_handle );

			SMRAW_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_SMRAW_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libsmraw_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmraw_io_handle_free function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_io_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libsmraw_io_handle_free(
	          NULL,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libsmraw_io_handle_clear function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_io_handle_clear(
     void )
{
	libcerror_error_t *error        = NULL;
	libsmraw_io_handle_t *io_handle = NULL;
	int result                      = 0;

	/* Initialize test
	 */
	result = libsmraw_io_handle_initialize(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libsmraw_io_handle_clear(
	          io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libsmraw_io_handle_clear(
	          NULL,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_SMRAW_TEST_MEMORY )

	/* Test libsmraw_io_handle_clear with memset failing
	 */
	smraw_test_memset_attempts_before_fail = 0;

	result = libsmraw_io_handle_clear(
	          io_handle,
	          &error );

	if( smraw_test_memset_attempts_before_fail != -1 )
	{
		smraw_test_memset_attempts_before_fail = -1;
	}
	else
	{
		SMRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		SMRAW_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_SMRAW_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libsmraw_io_handle_free(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libsmraw_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmraw_io_handle_get_basename_size function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_io_handle_get_basename_size(
     void )
{
	libcerror_error_t *error        = NULL;
	libsmraw_io_handle_t *io_handle = NULL;
	size_t basename_size            = 0;
	int result                      = 0;

	/* Initialize test
	 */
	result = libsmraw_io_handle_initialize(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libsmraw_io_handle_get_basename_size(
	          NULL,
	          &basename_size,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 * On a newly initialized IO handle the basename is missing
	 */
	result = libsmraw_io_handle_get_basename_size(
	          io_handle,
	          &basename_size,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Set the basename and test again
	 */
	result = libsmraw_io_handle_set_basename(
	          io_handle,
	          "test",
	          4,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_get_basename_size(
	          io_handle,
	          &basename_size,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	SMRAW_TEST_ASSERT_EQUAL_SIZE(
	 "basename_size",
	 basename_size,
	 (size_t) 5 );

	result = libsmraw_io_handle_get_basename_size(
	          io_handle,
	          NULL,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );
	/* Clean up
	 */
	result = libsmraw_io_handle_free(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libsmraw_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmraw_io_handle_set_basename function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_io_handle_set_basename(
     void )
{
	libcerror_error_t *error        = NULL;
	libsmraw_io_handle_t *io_handle = NULL;
	size_t basename_size            = 0;
	int result                      = 0;

#if defined( HAVE_SMRAW_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memcpy_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test error cases
	 */
	result = libsmraw_io_handle_set_basename(
	          NULL,
	          "test",
	          4,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Initialize test
	 */
	result = libsmraw_io_handle_initialize(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_set_basename(
	          io_handle,
	          NULL,
	          4,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libsmraw_io_handle_set_basename(
	          io_handle,
	          "test",
	          0,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libsmraw_io_handle_set_basename(
	          io_handle,
	          "test",
	          ( (size_t) SSIZE_MAX ) + 1,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = libsmraw_io_handle_set_basename(
	          io_handle,
	          "test",
	          4,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_get_basename_size(
	          io_handle,
	          &basename_size,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	SMRAW_TEST_ASSERT_EQUAL_SIZE(
	 "basename_size",
	 basename_size,
	 (size_t) 5 );

	/* Overwrite existing basename
	 */
	result = libsmraw_io_handle_set_basename(
	          io_handle,
	          "test2",
	          5,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_get_basename_size(
	          io_handle,
	          &basename_size,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	SMRAW_TEST_ASSERT_EQUAL_SIZE(
	 "basename_size",
	 basename_size,
	 (size_t) 6 );

#if defined( HAVE_SMRAW_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libsmraw_io_handle_set_basename with malloc failing
		 */
		smraw_test_malloc_attempts_before_fail = test_number;

		result = libsmraw_io_handle_set_basename(
		          io_handle,
		          "test",
		          4,
		          &error );

		if( smraw_test_malloc_attempts_before_fail != -1 )
		{
			smraw_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			SMRAW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			SMRAW_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test libsmraw_io_handle_set_basename with memcpy failing
		 */
		smraw_test_memcpy_attempts_before_fail = test_number;

		result = libsmraw_io_handle_set_basename(
		          io_handle,
		          "test",
		          4,
		          &error );

		if( smraw_test_memcpy_attempts_before_fail != -1 )
		{
			smraw_test_memcpy_attempts_before_fail = -1;
		}
		else
		{
			SMRAW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			SMRAW_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_SMRAW_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libsmraw_io_handle_free(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libsmraw_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmraw_io_handle_get_basename function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_io_handle_get_basename(
     void )
{
	char basename[ 5 ];

	libcerror_error_t *error        = NULL;
	libsmraw_io_handle_t *io_handle = NULL;
	int result                      = 0;

#if defined( HAVE_SMRAW_TEST_MEMORY )
	int number_of_memcpy_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test error cases
	 */
	result = libsmraw_io_handle_get_basename(
	          NULL,
	          basename,
	          sizeof( basename ),
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Initialize test
	 */
	result = libsmraw_io_handle_initialize(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 * On a newly initialized IO handle the basename is missing
	 */
	result = libsmraw_io_handle_get_basename(
	          io_handle,
	          basename,
	          sizeof( basename ),
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Set the basename and test again
	 */
	result = libsmraw_io_handle_set_basename(
	          io_handle,
	          "test",
	          4,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_get_basename(
	          io_handle,
	          NULL,
	          sizeof( basename ),
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libsmraw_io_handle_get_basename(
	          io_handle,
	          basename,
	          4,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = libsmraw_io_handle_get_basename(
	          io_handle,
	          basename,
	          sizeof( basename ),
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 narrow_string_compare(
	  basename,
	  "test",
	  4 ),
	 0 );

#if defined( HAVE_SMRAW_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test libsmraw_io_handle_get_basename with memcpy failing
		 */
		smraw_test_memcpy_attempts_before_fail = test_number;

		result = libsmraw_io_handle_get_basename(
		          io_handle,
		          basename,
		          sizeof( basename ),
		          &error );

		if( smraw_test_memcpy_attempts_before_fail != -1 )
		{
			smraw_test_memcpy_attempts_before_fail = -1;
		}
		else
		{
			SMRAW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			SMRAW_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_SMRAW_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libsmraw_io_handle_free(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libsmraw_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libsmraw_io_handle_get_basename_size_wide function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_io_handle_get_basename_size_wide(
     void )
{
	libcerror_error_t *error        = NULL;
	libsmraw_io_handle_t *io_handle = NULL;
	size_t basename_size_wide       = 0;
	int result                      = 0;

	/* Initialize test
	 */
	result = libsmraw_io_handle_initialize(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libsmraw_io_handle_get_basename_size_wide(
	          NULL,
	          &basename_size_wide,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 * On a newly initialized IO handle the basename is missing
	 */
	result = libsmraw_io_handle_get_basename_size_wide(
	          io_handle,
	          &basename_size_wide,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Set the basename and test again
	 */
	result = libsmraw_io_handle_set_basename_wide(
	          io_handle,
	          L"test",
	          4,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_get_basename_size_wide(
	          io_handle,
	          &basename_size_wide,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_get_basename_size_wide(
	          io_handle,
	          NULL,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );
	/* Clean up
	 */
	result = libsmraw_io_handle_free(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libsmraw_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmraw_io_handle_set_basename_wide function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_io_handle_set_basename_wide(
     void )
{
	libcerror_error_t *error        = NULL;
	libsmraw_io_handle_t *io_handle = NULL;
	int result                      = 0;

	/* Test error cases
	 */
	result = libsmraw_io_handle_set_basename_wide(
	          NULL,
	          L"test",
	          4,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Initialize test
	 */
	result = libsmraw_io_handle_initialize(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_set_basename_wide(
	          io_handle,
	          NULL,
	          4,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libsmraw_io_handle_set_basename_wide(
	          io_handle,
	          L"test",
	          0,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libsmraw_io_handle_set_basename_wide(
	          io_handle,
	          L"test",
	          ( (size_t) SSIZE_MAX ) + 1,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = libsmraw_io_handle_set_basename_wide(
	          io_handle,
	          L"test",
	          4,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_set_basename_wide(
	          io_handle,
	          L"test2",
	          5,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libsmraw_io_handle_free(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libsmraw_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmraw_io_handle_get_basename_wide function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_io_handle_get_basename_wide(
     void )
{
	wchar_t basename[ 16 ];

	libcerror_error_t *error        = NULL;
	libsmraw_io_handle_t *io_handle = NULL;
	size_t basename_size            = 0;
	int result                      = 0;

	/* Test error cases
	 */
	result = libsmraw_io_handle_get_basename_wide(
	          NULL,
	          basename,
	          16,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Initialize test
	 */
	result = libsmraw_io_handle_initialize(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 * On a newly initialized IO handle the basename is missing
	 */
	result = libsmraw_io_handle_get_basename_wide(
	          io_handle,
	          basename,
	          16,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Set the basename and test again
	 */
	result = libsmraw_io_handle_set_basename_wide(
	          io_handle,
	          L"test",
	          4,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_get_basename_size_wide(
	          io_handle,
	          &basename_size,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_get_basename_wide(
	          io_handle,
	          NULL,
	          16,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libsmraw_io_handle_get_basename_wide(
	          io_handle,
	          basename,
	          4,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libsmraw_io_handle_get_basename_wide(
	          io_handle,
	          basename,
	          16,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 wide_string_compare(
	  basename,
	  L"test",
	  4 ),
	 0 );
	/* Clean up
	 */
	result = libsmraw_io_handle_free(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libsmraw_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libsmraw_io_handle_get_maximum_segment_size function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_io_handle_get_maximum_segment_size(
     void )
{
	libcerror_error_t *error        = NULL;
	libsmraw_io_handle_t *io_handle = NULL;
	size64_t maximum_segment_size   = 0;
	int maximum_segment_size_is_set = 0;
	int result                      = 0;

	/* Initialize test
	 */
	result = libsmraw_io_handle_initialize(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libsmraw_io_handle_get_maximum_segment_size(
	          io_handle,
	          &maximum_segment_size,
	          &error );

	SMRAW_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	maximum_segment_size_is_set = result;

	/* Test error cases
	 */
	result = libsmraw_io_handle_get_maximum_segment_size(
	          NULL,
	          &maximum_segment_size,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( maximum_segment_size_is_set != 0 )
	{
		result = libsmraw_io_handle_get_maximum_segment_size(
		          io_handle,
		          NULL,
		          &error );

		SMRAW_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		SMRAW_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Clean up
	 */
	result = libsmraw_io_handle_free(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libsmraw_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmraw_io_handle_set_maximum_segment_size function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_io_handle_set_maximum_segment_size(
     void )
{
	libcerror_error_t *error        = NULL;
	libsmraw_io_handle_t *io_handle = NULL;
	size64_t maximum_segment_size   = 0;
	int result                      = 0;

	/* Test error cases
	 */
	result = libsmraw_io_handle_set_maximum_segment_size(
	          NULL,
	          1024,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Initialize test
	 */
	result = libsmraw_io_handle_initialize(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libsmraw_io_handle_set_maximum_segment_size(
	          io_handle,
	          1024,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_get_maximum_segment_size(
	          io_handle,
	          &maximum_segment_size,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	SMRAW_TEST_ASSERT_EQUAL_UINT64(
	 "maximum_segment_size",
	 (uint64_t) maximum_segment_size,
	 (uint64_t) 1024 );

	/* Clean up
	 */
	result = libsmraw_io_handle_free(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libsmraw_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmraw_io_handle_create_segment function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_io_handle_create_segment(
     void )
{
	libcerror_error_t *error        = NULL;
	libsmraw_io_handle_t *io_handle = NULL;
	libbfio_pool_t *file_io_pool    = NULL;
	off64_t segment_offset          = 0;
	size64_t segment_size           = 0;
	uint32_t segment_flags          = 0;
	int segment_file_index          = 0;
	int result                      = 0;

#if defined( HAVE_SMRAW_TEST_MEMORY )
	int number_of_malloc_fail_tests = 8;
	int test_number                 = 0;
#endif

	/* Test error cases
	 */
	result = libsmraw_io_handle_create_segment(
	          NULL,
	          NULL,
	          0,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Initialize test
	 */
	result = libsmraw_io_handle_initialize(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_create_segment(
	          io_handle,
	          NULL,
	          0,
	          NULL,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libsmraw_io_handle_create_segment(
	          io_handle,
	          NULL,
	          0,
	          &segment_file_index,
	          NULL,
	          &segment_size,
	          &segment_flags,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libsmraw_io_handle_create_segment(
	          io_handle,
	          NULL,
	          0,
	          &segment_file_index,
	          &segment_offset,
	          NULL,
	          &segment_flags,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libsmraw_io_handle_create_segment(
	          io_handle,
	          NULL,
	          0,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          NULL,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases
	 * On a newly initialized IO handle the basename is missing
	 */
	result = libsmraw_io_handle_create_segment(
	          io_handle,
	          NULL,
	          0,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Set the basename and create a segment file
	 */
	result = libsmraw_io_handle_set_basename(
	          io_handle,
	          "smraw_test_io_handle",
	          20,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          0,
	          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_pool",
	 file_io_pool );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libsmraw_io_handle_create_segment(
	          io_handle,
	          file_io_pool,
	          0,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "segment_file_index",
	 segment_file_index,
	 0 );

	SMRAW_TEST_ASSERT_EQUAL_INT64(
	 "segment_offset",
	 segment_offset,
	 (int64_t) 0 );

	SMRAW_TEST_ASSERT_EQUAL_UINT64(
	 "segment_size",
	 (uint64_t) segment_size,
	 (uint64_t) LIBSMRAW_DEFAULT_MAXIMUM_SEGMENT_SIZE );

	SMRAW_TEST_ASSERT_EQUAL_UINT32(
	 "segment_flags",
	 segment_flags,
	 (uint32_t) 0 );

	/* Test regular cases
	 * With a maximum segment size of 0 the segment size is the maximum possible
	 */
	result = libsmraw_io_handle_set_maximum_segment_size(
	          io_handle,
	          0,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_create_segment(
	          io_handle,
	          file_io_pool,
	          1,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "segment_file_index",
	 segment_file_index,
	 1 );

	SMRAW_TEST_ASSERT_EQUAL_INT64(
	 "segment_offset",
	 segment_offset,
	 (int64_t) 0 );

	SMRAW_TEST_ASSERT_EQUAL_UINT64(
	 "segment_size",
	 (uint64_t) segment_size,
	 (uint64_t) INT64_MAX );

	SMRAW_TEST_ASSERT_EQUAL_UINT32(
	 "segment_flags",
	 segment_flags,
	 (uint32_t) 0 );

	/* Test error cases
	 * NULL file IO pool after basename is set
	 */
	result = libsmraw_io_handle_create_segment(
	          io_handle,
	          NULL,
	          2,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_SMRAW_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libsmraw_io_handle_create_segment with malloc failing
		 */
		smraw_test_malloc_attempts_before_fail = test_number;

		result = libsmraw_io_handle_create_segment(
		          io_handle,
		          file_io_pool,
		          2 + test_number,
		          &segment_file_index,
		          &segment_offset,
		          &segment_size,
		          &segment_flags,
		          &error );

		if( smraw_test_malloc_attempts_before_fail != -1 )
		{
			smraw_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			SMRAW_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			SMRAW_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_SMRAW_TEST_MEMORY ) */

	/* Test error case with invalid path basename so open fails
	 */
	result = libsmraw_io_handle_set_basename(
	          io_handle,
	          "nonexistent_smraw_test_dir/test",
	          31,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_create_segment(
	          io_handle,
	          file_io_pool,
	          0,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "file_io_pool",
	 file_io_pool );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_free(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libsmraw_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmraw_io_handle_write_segment_data function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_io_handle_write_segment_data(
     void )
{
	uint8_t segment_data[ 16 ];

	libcerror_error_t *error        = NULL;
	libsmraw_io_handle_t *io_handle = NULL;
	libbfio_pool_t *file_io_pool    = NULL;
	off64_t segment_offset          = 0;
	size64_t segment_size           = 0;
	uint32_t segment_flags          = 0;
	ssize_t write_count             = 0;
	int segment_file_index          = 0;
	int result                      = 0;

	/* Test error cases
	 */
	result = libsmraw_io_handle_write_segment_data(
	          NULL,
	          NULL,
	          0,
	          0,
	          NULL,
	          0,
	          0,
	          0,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Initialize test
	 */
	result = libsmraw_io_handle_initialize(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_set_basename(
	          io_handle,
	          "smraw_test_io_handle",
	          20,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          0,
	          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_pool",
	 file_io_pool );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_create_segment(
	          io_handle,
	          file_io_pool,
	          0,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	if( memory_set(
	     segment_data,
	     0x42,
	     sizeof( segment_data ) ) == NULL )
	{
		goto on_error;
	}
	write_count = libsmraw_io_handle_write_segment_data(
	               io_handle,
	               file_io_pool,
	               0,
	               segment_file_index,
	               segment_data,
	               sizeof( segment_data ),
	               0,
	               0,
	               &error );

	SMRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) sizeof( segment_data ) );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "file_io_pool",
	 file_io_pool );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_free(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libsmraw_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmraw_io_handle_read_segment_data function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_io_handle_read_segment_data(
     void )
{
	uint8_t segment_data[ 16 ];
	uint8_t read_segment_data[ 16 ];

	libcerror_error_t *error         = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libsmraw_io_handle_t *io_handle  = NULL;
	libbfio_pool_t *file_io_pool     = NULL;
	off64_t segment_offset           = 0;
	size_t string_length             = 0;
	ssize_t read_count               = 0;
	ssize_t write_count              = 0;
	int result                       = 0;

	/* Test error cases
	 */
	result = libsmraw_io_handle_read_segment_data(
	          NULL,
	          NULL,
	          0,
	          0,
	          NULL,
	          0,
	          0,
	          0,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Initialize test
	 */
	result = libsmraw_io_handle_initialize(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          1,
	          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_pool",
	 file_io_pool );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	string_length = system_string_length(
	                 _SYSTEM_STRING( "smraw_test_io_handle_read_segment_data.raw" ) );

	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          _SYSTEM_STRING( "smraw_test_io_handle_read_segment_data.raw" ),
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          _SYSTEM_STRING( "smraw_test_io_handle_read_segment_data.raw" ),
	          string_length,
	          &error );
#endif

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_pool_set_handle(
	          file_io_pool,
	          0,
	          file_io_handle,
	          LIBBFIO_OPEN_READ_WRITE,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_io_handle = NULL;

	/* Test regular cases
	 * Write data, seek back to the start and read it back
	 */
	if( memory_set(
	     segment_data,
	     0x42,
	     sizeof( segment_data ) ) == NULL )
	{
		goto on_error;
	}
	write_count = libsmraw_io_handle_write_segment_data(
	               io_handle,
	               file_io_pool,
	               0,
	               0,
	               segment_data,
	               sizeof( segment_data ),
	               0,
	               0,
	               &error );

	SMRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) sizeof( segment_data ) );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	segment_offset = libsmraw_io_handle_seek_segment_offset(
	                  io_handle,
	                  file_io_pool,
	                  0,
	                  0,
	                  0,
	                  &error );

	SMRAW_TEST_ASSERT_EQUAL_INT64(
	 "segment_offset",
	 segment_offset,
	 (int64_t) 0 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libsmraw_io_handle_read_segment_data(
	              io_handle,
	              file_io_pool,
	              0,
	              0,
	              read_segment_data,
	              sizeof( read_segment_data ),
	              0,
	              0,
	              &error );

	SMRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( read_segment_data ) );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 memory_compare(
	  read_segment_data,
	  segment_data,
	  sizeof( read_segment_data ) ),
	 0 );

	/* Test error cases
	 */
	read_count = libsmraw_io_handle_read_segment_data(
	              io_handle,
	              NULL,
	              0,
	              0,
	              read_segment_data,
	              sizeof( read_segment_data ),
	              0,
	              0,
	              &error );

	SMRAW_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "file_io_pool",
	 file_io_pool );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_free(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libsmraw_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmraw_io_handle_seek_segment_offset function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_io_handle_seek_segment_offset(
     void )
{
	libcerror_error_t *error        = NULL;
	libsmraw_io_handle_t *io_handle = NULL;
	libbfio_pool_t *file_io_pool    = NULL;
	off64_t segment_offset          = 0;
	size64_t segment_size           = 0;
	uint32_t segment_flags          = 0;
	int segment_file_index          = 0;
	int result                      = 0;

	/* Test error cases
	 */
	result = libsmraw_io_handle_seek_segment_offset(
	          NULL,
	          NULL,
	          0,
	          0,
	          0,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Initialize test
	 */
	result = libsmraw_io_handle_initialize(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_set_basename(
	          io_handle,
	          "smraw_test_io_handle",
	          20,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          0,
	          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_pool",
	 file_io_pool );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_create_segment(
	          io_handle,
	          file_io_pool,
	          0,
	          &segment_file_index,
	          &segment_offset,
	          &segment_size,
	          &segment_flags,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	segment_offset = libsmraw_io_handle_seek_segment_offset(
	                  io_handle,
	                  file_io_pool,
	                  0,
	                  segment_file_index,
	                  0,
	                  &error );

	SMRAW_TEST_ASSERT_EQUAL_INT64(
	 "segment_offset",
	 segment_offset,
	 (int64_t) 0 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	segment_offset = libsmraw_io_handle_seek_segment_offset(
	                  io_handle,
	                  file_io_pool,
	                  0,
	                  segment_file_index,
	                  4,
	                  &error );

	SMRAW_TEST_ASSERT_EQUAL_INT64(
	 "segment_offset",
	 segment_offset,
	 (int64_t) 4 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	segment_offset = libsmraw_io_handle_seek_segment_offset(
	                  io_handle,
	                  NULL,
	                  0,
	                  segment_file_index,
	                  0,
	                  &error );

	SMRAW_TEST_ASSERT_EQUAL_INT64(
	 "segment_offset",
	 segment_offset,
	 (int64_t) -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "file_io_pool",
	 file_io_pool );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_io_handle_free(
	          &io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libsmraw_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBSMRAW_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc SMRAW_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] SMRAW_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc SMRAW_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] SMRAW_TEST_ATTRIBUTE_UNUSED )
#endif
{
	SMRAW_TEST_UNREFERENCED_PARAMETER( argc )
	SMRAW_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBSMRAW_DLL_IMPORT )

	SMRAW_TEST_RUN(
	 "libsmraw_io_handle_initialize",
	 smraw_test_io_handle_initialize );

	SMRAW_TEST_RUN(
	 "libsmraw_io_handle_free",
	 smraw_test_io_handle_free );

	SMRAW_TEST_RUN(
	 "libsmraw_io_handle_clear",
	 smraw_test_io_handle_clear );

	SMRAW_TEST_RUN(
	 "libsmraw_io_handle_create_segment",
	 smraw_test_io_handle_create_segment );

	SMRAW_TEST_RUN(
	 "libsmraw_io_handle_read_segment_data",
	 smraw_test_io_handle_read_segment_data );

	SMRAW_TEST_RUN(
	 "libsmraw_io_handle_write_segment_data",
	 smraw_test_io_handle_write_segment_data );

	SMRAW_TEST_RUN(
	 "libsmraw_io_handle_seek_segment_offset",
	 smraw_test_io_handle_seek_segment_offset );

	SMRAW_TEST_RUN(
	 "libsmraw_io_handle_get_basename_size",
	 smraw_test_io_handle_get_basename_size );

	SMRAW_TEST_RUN(
	 "libsmraw_io_handle_set_basename",
	 smraw_test_io_handle_set_basename );

	SMRAW_TEST_RUN(
	 "libsmraw_io_handle_get_basename",
	 smraw_test_io_handle_get_basename );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	SMRAW_TEST_RUN(
	 "libsmraw_io_handle_get_basename_size_wide",
	 smraw_test_io_handle_get_basename_size_wide );

	SMRAW_TEST_RUN(
	 "libsmraw_io_handle_set_basename_wide",
	 smraw_test_io_handle_set_basename_wide );

	SMRAW_TEST_RUN(
	 "libsmraw_io_handle_get_basename_wide",
	 smraw_test_io_handle_get_basename_wide );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	SMRAW_TEST_RUN(
	 "libsmraw_io_handle_get_maximum_segment_size",
	 smraw_test_io_handle_get_maximum_segment_size );

	SMRAW_TEST_RUN(
	 "libsmraw_io_handle_set_maximum_segment_size",
	 smraw_test_io_handle_set_maximum_segment_size );

#endif /* defined( __GNUC__ ) && !defined( LIBSMRAW_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBSMRAW_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

