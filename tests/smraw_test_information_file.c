/*
 * Library information_file type test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "smraw_test_functions.h"
#include "smraw_test_libcerror.h"
#include "smraw_test_libfvalue.h"
#include "smraw_test_libsmraw.h"
#include "smraw_test_macros.h"
#include "smraw_test_memory.h"
#include "smraw_test_unused.h"

#include "../libsmraw/libsmraw_information_file.h"

#if defined( __GNUC__ ) && !defined( LIBSMRAW_DLL_IMPORT )

/* Tests the libsmraw_information_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_information_file_initialize(
     void )
{
	libcerror_error_t *error                      = NULL;
	libsmraw_information_file_t *information_file = NULL;
	int result                                    = 0;

#if defined( HAVE_SMRAW_TEST_MEMORY )
	int number_of_malloc_fail_tests               = 1;
	int number_of_memset_fail_tests               = 1;
	int test_number                               = 0;
#endif

	/* Test regular cases
	 */
	result = libsmraw_information_file_initialize(
	          &information_file,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "information_file",
	 information_file );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_information_file_free(
	          &information_file,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "information_file",
	 information_file );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libsmraw_information_file_initialize(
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

	information_file = (libsmraw_information_file_t *) 0x12345678UL;

	result = libsmraw_information_file_initialize(
	          &information_file,
	          &error );

	information_file = NULL;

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
		/* Test libsmraw_information_file_initialize with malloc failing
		 */
		smraw_test_malloc_attempts_before_fail = test_number;

		result = libsmraw_information_file_initialize(
		          &information_file,
		          &error );

		if( smraw_test_malloc_attempts_before_fail != -1 )
		{
			smraw_test_malloc_attempts_before_fail = -1;

			if( information_file != NULL )
			{
				libsmraw_information_file_free(
				 &information_file,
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
			 "information_file",
			 information_file );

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
		/* Test libsmraw_information_file_initialize with memset failing
		 */
		smraw_test_memset_attempts_before_fail = test_number;

		result = libsmraw_information_file_initialize(
		          &information_file,
		          &error );

		if( smraw_test_memset_attempts_before_fail != -1 )
		{
			smraw_test_memset_attempts_before_fail = -1;

			if( information_file != NULL )
			{
				libsmraw_information_file_free(
				 &information_file,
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
			 "information_file",
			 information_file );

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
	if( information_file != NULL )
	{
		libsmraw_information_file_free(
		 &information_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmraw_information_file_free function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_information_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libsmraw_information_file_free(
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

/* Tests the libsmraw_information_file_open function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_information_file_open(
     void )
{
	libcerror_error_t *error                      = NULL;
	libsmraw_information_file_t *information_file = NULL;
	int result                                    = 0;

	/* Test error cases
	 */
	result = libsmraw_information_file_open(
	          NULL,
	          _SYSTEM_STRING( "smraw_test_information_file_open.raw.info" ),
	          LIBSMRAW_OPEN_WRITE,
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
	result = libsmraw_information_file_initialize(
	          &information_file,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "information_file",
	 information_file );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_information_file_open(
	          information_file,
	          NULL,
	          LIBSMRAW_OPEN_WRITE,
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

	result = libsmraw_information_file_open(
	          information_file,
	          _SYSTEM_STRING( "smraw_test_information_file_open.raw.info" ),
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

	result = libsmraw_information_file_open(
	          information_file,
	          _SYSTEM_STRING( "nonexistent_smraw_test_information_file.raw.info" ),
	          LIBSMRAW_OPEN_READ,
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

	/* Test open for writing
	 */
	result = libsmraw_information_file_open(
	          information_file,
	          _SYSTEM_STRING( "smraw_test_information_file_open.raw.info" ),
	          LIBSMRAW_OPEN_WRITE,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case when already open
	 */
	result = libsmraw_information_file_open(
	          information_file,
	          _SYSTEM_STRING( "smraw_test_information_file_open.raw.info" ),
	          LIBSMRAW_OPEN_WRITE,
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

	result = libsmraw_information_file_close(
	          information_file,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open for reading
	 */
	result = libsmraw_information_file_open(
	          information_file,
	          _SYSTEM_STRING( "smraw_test_information_file_open.raw.info" ),
	          LIBSMRAW_OPEN_READ,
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
	result = libsmraw_information_file_free(
	          &information_file,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "information_file",
	 information_file );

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
	if( information_file != NULL )
	{
		libsmraw_information_file_free(
		 &information_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmraw_information_file_close function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_information_file_close(
     void )
{
	libcerror_error_t *error                      = NULL;
	libsmraw_information_file_t *information_file = NULL;
	int result                                    = 0;

	/* Test error cases
	 */
	result = libsmraw_information_file_close(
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

	/* Initialize test
	 */
	result = libsmraw_information_file_initialize(
	          &information_file,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "information_file",
	 information_file );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Closing an unopened information file returns 0
	 */
	result = libsmraw_information_file_close(
	          information_file,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libsmraw_information_file_free(
	          &information_file,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "information_file",
	 information_file );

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
	if( information_file != NULL )
	{
		libsmraw_information_file_free(
		 &information_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmraw_information_file_set_name function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_information_file_set_name(
     void )
{
	libcerror_error_t *error                      = NULL;
	libsmraw_information_file_t *information_file = NULL;
	int result                                    = 0;

#if defined( HAVE_SMRAW_TEST_MEMORY )
	int number_of_malloc_fail_tests               = 1;
	int number_of_memcpy_fail_tests               = 1;
	int test_number                               = 0;
#endif

	/* Test error cases
	 */
	result = libsmraw_information_file_set_name(
	          NULL,
	          _SYSTEM_STRING( "test" ),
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
	result = libsmraw_information_file_initialize(
	          &information_file,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "information_file",
	 information_file );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_information_file_set_name(
	          information_file,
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

	result = libsmraw_information_file_set_name(
	          information_file,
	          _SYSTEM_STRING( "test" ),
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
	result = libsmraw_information_file_set_name(
	          information_file,
	          _SYSTEM_STRING( "test" ),
	          4,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Overwrite existing name
	 */
	result = libsmraw_information_file_set_name(
	          information_file,
	          _SYSTEM_STRING( "test2" ),
	          5,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_SMRAW_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libsmraw_information_file_set_name with malloc failing
		 */
		smraw_test_malloc_attempts_before_fail = test_number;

		result = libsmraw_information_file_set_name(
		          information_file,
		          _SYSTEM_STRING( "test" ),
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
		/* Test libsmraw_information_file_set_name with memcpy failing
		 */
		smraw_test_memcpy_attempts_before_fail = test_number;

		result = libsmraw_information_file_set_name(
		          information_file,
		          _SYSTEM_STRING( "test" ),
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
	result = libsmraw_information_file_free(
	          &information_file,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "information_file",
	 information_file );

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
	if( information_file != NULL )
	{
		libsmraw_information_file_free(
		 &information_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmraw_information_file_read_section function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_information_file_read_section(
     void )
{
	FILE *file_stream                             = NULL;
	libcerror_error_t *error                      = NULL;
	libfvalue_table_t *values_table               = NULL;
	libsmraw_information_file_t *information_file = NULL;
	int number_of_values                          = 0;
	int result                                    = 0;

	/* Create a test information file
	 */
	file_stream = file_stream_open(
	               "smraw_test_information_file_read.raw.info",
	               FILE_STREAM_OPEN_WRITE );

	if( file_stream == NULL )
	{
		goto on_error;
	}
	if( fprintf(
	     file_stream,
	     "<test_section>\n"
	     "\t<test_value>hello</test_value>\n"
	     "\t<number_value>42</number_value>\n"
	     "</test_section>\n"
	     "\n"
	     "<other_section>\n"
	     "</other_section>\n" ) < 0 )
	{
		goto on_error;
	}
	if( file_stream_close( file_stream ) != 0 )
	{
		goto on_error;
	}
	file_stream = NULL;

	/* Test error cases
	 */
	result = libsmraw_information_file_read_section(
	          NULL,
	          (uint8_t *) "test_section",
	          12,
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

	/* Initialize test
	 */
	result = libsmraw_information_file_initialize(
	          &information_file,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "information_file",
	 information_file );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 * On a newly initialized information file the file stream is missing
	 */
	result = libsmraw_information_file_read_section(
	          information_file,
	          (uint8_t *) "test_section",
	          12,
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

	/* Open the information file and initialize the values table
	 */
	result = libsmraw_information_file_open(
	          information_file,
	          _SYSTEM_STRING( "smraw_test_information_file_read.raw.info" ),
	          LIBSMRAW_OPEN_READ,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_initialize(
	          &values_table,
	          0,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "values_table",
	 values_table );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_information_file_read_section(
	          information_file,
	          NULL,
	          12,
	          values_table,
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

	result = libsmraw_information_file_read_section(
	          information_file,
	          (uint8_t *) "test_section",
	          ( (size_t) SSIZE_MAX ) + 1,
	          values_table,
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
	result = libsmraw_information_file_read_section(
	          information_file,
	          (uint8_t *) "test_section",
	          12,
	          values_table,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_get_number_of_values(
	          values_table,
	          &number_of_values,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "number_of_values",
	 number_of_values,
	 2 );

	/* Test a section that does not exist
	 */
	result = libsmraw_information_file_read_section(
	          information_file,
	          (uint8_t *) "missing_section",
	          15,
	          values_table,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test an empty section
	 */
	result = libsmraw_information_file_read_section(
	          information_file,
	          (uint8_t *) "other_section",
	          13,
	          values_table,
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
	result = libfvalue_table_free(
	          &values_table,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "values_table",
	 values_table );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_information_file_free(
	          &information_file,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "information_file",
	 information_file );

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
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( values_table != NULL )
	{
		libfvalue_table_free(
		 &values_table,
		 NULL );
	}
	if( information_file != NULL )
	{
		libsmraw_information_file_free(
		 &information_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmraw_information_file_write_section function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_information_file_write_section(
     void )
{
	libcerror_error_t *error                      = NULL;
	libfvalue_table_t *values_table               = NULL;
	libfvalue_value_t *value                      = NULL;
	libsmraw_information_file_t *information_file = NULL;
	int result                                    = 0;

	/* Test error cases
	 */
	result = libsmraw_information_file_write_section(
	          NULL,
	          (uint8_t *) "test_section",
	          12,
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

	/* Initialize test
	 */
	result = libsmraw_information_file_initialize(
	          &information_file,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "information_file",
	 information_file );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 * On a newly initialized information file the file stream is missing
	 */
	result = libsmraw_information_file_write_section(
	          information_file,
	          (uint8_t *) "test_section",
	          12,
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

	/* Open the information file for writing and initialize the values table
	 */
	result = libsmraw_information_file_open(
	          information_file,
	          _SYSTEM_STRING( "smraw_test_information_file_write.raw.info" ),
	          LIBSMRAW_OPEN_WRITE,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_initialize(
	          &values_table,
	          0,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "values_table",
	 values_table );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_information_file_write_section(
	          information_file,
	          NULL,
	          12,
	          values_table,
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

	result = libsmraw_information_file_write_section(
	          information_file,
	          (uint8_t *) "test_section",
	          ( (size_t) SSIZE_MAX ) + 1,
	          values_table,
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

	result = libsmraw_information_file_write_section(
	          information_file,
	          (uint8_t *) "test_section",
	          12,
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

	/* Populate values table with entries to test writing values
	 */
	result = libfvalue_value_type_initialize(
	          &value,
	          LIBFVALUE_VALUE_TYPE_STRING_UTF8,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "value",
	 value );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_set_identifier(
	          value,
	          (uint8_t *) "test_key",
	          9,
	          LIBFVALUE_VALUE_IDENTIFIER_FLAG_MANAGED,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_copy_from_utf8_string(
	          value,
	          0,
	          (uint8_t *) "test_val",
	          8,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_set_value(
	          values_table,
	          value,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	value = NULL;

	/* Test regular cases
	 */
	result = libsmraw_information_file_write_section(
	          information_file,
	          (uint8_t *) "test_section",
	          12,
	          values_table,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read the section back into a fresh values table
	 */
	result = libfvalue_table_free(
	          &values_table,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "values_table",
	 values_table );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_initialize(
	          &values_table,
	          0,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "values_table",
	 values_table );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_information_file_close(
	          information_file,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_information_file_open(
	          information_file,
	          _SYSTEM_STRING( "smraw_test_information_file_write.raw.info" ),
	          LIBSMRAW_OPEN_READ,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_information_file_read_section(
	          information_file,
	          (uint8_t *) "test_section",
	          12,
	          values_table,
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
	result = libfvalue_table_free(
	          &values_table,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "values_table",
	 values_table );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_information_file_free(
	          &information_file,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "information_file",
	 information_file );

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
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( values_table != NULL )
	{
		libfvalue_table_free(
		 &values_table,
		 NULL );
	}
	if( information_file != NULL )
	{
		libsmraw_information_file_free(
		 &information_file,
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
	 "libsmraw_information_file_initialize",
	 smraw_test_information_file_initialize );

	SMRAW_TEST_RUN(
	 "libsmraw_information_file_free",
	 smraw_test_information_file_free );

	SMRAW_TEST_RUN(
	 "libsmraw_information_file_open",
	 smraw_test_information_file_open );

	SMRAW_TEST_RUN(
	 "libsmraw_information_file_close",
	 smraw_test_information_file_close );

	SMRAW_TEST_RUN(
	 "libsmraw_information_file_set_name",
	 smraw_test_information_file_set_name );

	SMRAW_TEST_RUN(
	 "libsmraw_information_file_read_section",
	 smraw_test_information_file_read_section );

	SMRAW_TEST_RUN(
	 "libsmraw_information_file_write_section",
	 smraw_test_information_file_write_section );

#endif /* defined( __GNUC__ ) && !defined( LIBSMRAW_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBSMRAW_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

