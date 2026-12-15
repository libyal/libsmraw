/*
 * Library support functions test program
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

#include "../libsmraw/libsmraw_definitions.h"
#include "../libsmraw/libsmraw_support.h"

/* Tests the libsmraw_get_version function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_get_version(
     void )
{
	const char *version_string = NULL;
	int result                 = 0;

	version_string = libsmraw_get_version();

	result = narrow_string_compare(
	          version_string,
	          LIBSMRAW_VERSION_STRING,
	          9 );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libsmraw_get_access_flags_read function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_get_access_flags_read(
     void )
{
	int access_flags = 0;

	access_flags = libsmraw_get_access_flags_read();

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "access_flags",
	 access_flags,
	 LIBSMRAW_ACCESS_FLAG_READ );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libsmraw_get_access_flags_read_write function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_get_access_flags_read_write(
     void )
{
	int access_flags = 0;

	access_flags = libsmraw_get_access_flags_read_write();

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "access_flags",
	 access_flags,
	 (int) ( LIBSMRAW_ACCESS_FLAG_READ | LIBSMRAW_ACCESS_FLAG_WRITE ) );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libsmraw_get_access_flags_write function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_get_access_flags_write(
     void )
{
	int access_flags = 0;

	access_flags = libsmraw_get_access_flags_write();

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "access_flags",
	 access_flags,
	 LIBSMRAW_ACCESS_FLAG_WRITE );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libsmraw_get_codepage function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_get_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int codepage             = 0;
	int result               = 0;

	result = libsmraw_get_codepage(
	          &codepage,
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
	result = libsmraw_get_codepage(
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

/* Tests the libsmraw_set_codepage function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_set_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = libsmraw_set_codepage(
	          0,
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
	result = libsmraw_set_codepage(
	          -1,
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

#if defined( __GNUC__ ) && !defined( LIBSMRAW_DLL_IMPORT )

/* Tests the libsmraw_glob_append_segment_file function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_glob_append_segment_file(
     void )
{
	libcerror_error_t *error         = NULL;
	char **filenames                 = NULL;
	int number_of_filenames          = 0;
	int result                       = 0;

#if defined( HAVE_SMRAW_TEST_MEMORY )
	int number_of_realloc_fail_tests = 1;
	int test_number                  = 0;
#endif

	/* Test regular cases
	 */
	result = libsmraw_glob_append_segment_file(
	          &filenames,
	          &number_of_filenames,
	          "test.raw",
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "filenames",
	 filenames );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "number_of_filenames",
	 number_of_filenames,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 filenames );

	filenames           = NULL;
	number_of_filenames = 0;

	/* Test error cases
	 */
	result = libsmraw_glob_append_segment_file(
	          NULL,
	          &number_of_filenames,
	          "test.raw",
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

	result = libsmraw_glob_append_segment_file(
	          &filenames,
	          NULL,
	          "test.raw",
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

	result = libsmraw_glob_append_segment_file(
	          &filenames,
	          &number_of_filenames,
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

	for( test_number = 0;
	     test_number < number_of_realloc_fail_tests;
	     test_number++ )
	{
		/* Test libsmraw_glob_append_segment_file with realloc failing
		 */
		smraw_test_realloc_attempts_before_fail = test_number;

		result = libsmraw_glob_append_segment_file(
		          &filenames,
		          &number_of_filenames,
		          "test.raw",
		          &error );

		if( smraw_test_realloc_attempts_before_fail != -1 )
		{
			smraw_test_realloc_attempts_before_fail = -1;

			if( filenames != NULL )
			{
				memory_free(
				 filenames );

				filenames           = NULL;
				number_of_filenames = 0;
			}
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( filenames != NULL )
	{
		memory_free(
		 filenames );
	}
	return( 0 );
}

/* Tests the libsmraw_glob_exists_segment_file function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_glob_exists_segment_file(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	char *segment_filename           = NULL;
	size_t segment_filename_size     = 0;
	int result                       = 0;

#if defined( HAVE_SMRAW_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 2;
	int number_of_memcpy_fail_tests  = 2;
	int test_number                  = 0;
#endif

	/* Initialize test
	 */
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

	/* Test regular cases
	 */
	result = libsmraw_glob_exists_segment_file(
	          file_io_handle,
	          "nonexistent_smraw_test_file",
	          27,
	          ".raw",
	          4,
	          &segment_filename,
	          &segment_filename_size,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "segment_filename",
	 segment_filename );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 segment_filename );

	segment_filename      = NULL;
	segment_filename_size = 0;

	/* Test error cases
	 */
	result = libsmraw_glob_exists_segment_file(
	          NULL,
	          "test",
	          4,
	          ".raw",
	          4,
	          &segment_filename,
	          &segment_filename_size,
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

	result = libsmraw_glob_exists_segment_file(
	          file_io_handle,
	          NULL,
	          4,
	          ".raw",
	          4,
	          &segment_filename,
	          &segment_filename_size,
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

	result = libsmraw_glob_exists_segment_file(
	          file_io_handle,
	          "test",
	          (size_t) SSIZE_MAX + 1,
	          ".raw",
	          4,
	          &segment_filename,
	          &segment_filename_size,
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

	result = libsmraw_glob_exists_segment_file(
	          file_io_handle,
	          "test",
	          4,
	          ".raw",
	          (size_t) SSIZE_MAX + 1,
	          &segment_filename,
	          &segment_filename_size,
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

	result = libsmraw_glob_exists_segment_file(
	          file_io_handle,
	          "test",
	          4,
	          ".raw",
	          4,
	          NULL,
	          &segment_filename_size,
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

	result = libsmraw_glob_exists_segment_file(
	          file_io_handle,
	          "test",
	          4,
	          ".raw",
	          4,
	          &segment_filename,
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

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libsmraw_glob_exists_segment_file with malloc failing
		 */
		smraw_test_malloc_attempts_before_fail = test_number;

		result = libsmraw_glob_exists_segment_file(
		          file_io_handle,
		          "nonexistent_smraw_test_file",
		          27,
		          ".raw",
		          4,
		          &segment_filename,
		          &segment_filename_size,
		          &error );

		if( smraw_test_malloc_attempts_before_fail != -1 )
		{
			smraw_test_malloc_attempts_before_fail = -1;

			if( segment_filename != NULL )
			{
				memory_free(
				 segment_filename );

				segment_filename      = NULL;
				segment_filename_size = 0;
			}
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
		/* Test libsmraw_glob_exists_segment_file with memcpy failing
		 */
		smraw_test_memcpy_attempts_before_fail = test_number;

		result = libsmraw_glob_exists_segment_file(
		          file_io_handle,
		          "nonexistent_smraw_test_file",
		          27,
		          ".raw",
		          4,
		          &segment_filename,
		          &segment_filename_size,
		          &error );

		if( smraw_test_memcpy_attempts_before_fail != -1 )
		{
			smraw_test_memcpy_attempts_before_fail = -1;

			if( segment_filename != NULL )
			{
				memory_free(
				 segment_filename );

				segment_filename      = NULL;
				segment_filename_size = 0;
			}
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
	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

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
	if( segment_filename != NULL )
	{
		memory_free(
		 segment_filename );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libsmraw_glob_determine_naming_schema function
 * Returns 1 if successful or 0 if not
 */
int smraw_test_glob_determine_naming_schema(
     void )
{
	libcerror_error_t *error = NULL;
	uint8_t naming_schema    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libsmraw_glob_determine_naming_schema(
	          "dd",
	          2,
	          &naming_schema,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_EQUAL_UINT8(
	 "naming_schema",
	 naming_schema,
	 LIBSMRAW_SEGMENT_FILE_NAMING_SCHEMA_SINGLE );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_glob_determine_naming_schema(
	          "dmg",
	          3,
	          &naming_schema,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_EQUAL_UINT8(
	 "naming_schema",
	 naming_schema,
	 LIBSMRAW_SEGMENT_FILE_NAMING_SCHEMA_SINGLE );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_glob_determine_naming_schema(
	          "raw",
	          3,
	          &naming_schema,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_EQUAL_UINT8(
	 "naming_schema",
	 naming_schema,
	 LIBSMRAW_SEGMENT_FILE_NAMING_SCHEMA_SINGLE );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_glob_determine_naming_schema(
	          "1of5",
	          4,
	          &naming_schema,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_EQUAL_UINT8(
	 "naming_schema",
	 naming_schema,
	 LIBSMRAW_SEGMENT_FILE_NAMING_SCHEMA_X_OF_N );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_glob_determine_naming_schema(
	          "001",
	          3,
	          &naming_schema,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_EQUAL_UINT8(
	 "naming_schema",
	 naming_schema,
	 LIBSMRAW_SEGMENT_FILE_NAMING_SCHEMA_NUMERIC );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_glob_determine_naming_schema(
	          "aa",
	          2,
	          &naming_schema,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_EQUAL_UINT8(
	 "naming_schema",
	 naming_schema,
	 LIBSMRAW_SEGMENT_FILE_NAMING_SCHEMA_SPLIT );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_glob_determine_naming_schema(
	          "1234",
	          4,
	          &naming_schema,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMRAW_TEST_ASSERT_EQUAL_UINT8(
	 "naming_schema",
	 naming_schema,
	 LIBSMRAW_SEGMENT_FILE_NAMING_SCHEMA_UNKNOWN );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_glob_determine_naming_schema(
	          "1x34",
	          4,
	          &naming_schema,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMRAW_TEST_ASSERT_EQUAL_UINT8(
	 "naming_schema",
	 naming_schema,
	 LIBSMRAW_SEGMENT_FILE_NAMING_SCHEMA_UNKNOWN );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_glob_determine_naming_schema(
	          "1ox4",
	          4,
	          &naming_schema,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMRAW_TEST_ASSERT_EQUAL_UINT8(
	 "naming_schema",
	 naming_schema,
	 LIBSMRAW_SEGMENT_FILE_NAMING_SCHEMA_UNKNOWN );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_glob_determine_naming_schema(
	          "1ofX",
	          4,
	          &naming_schema,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMRAW_TEST_ASSERT_EQUAL_UINT8(
	 "naming_schema",
	 naming_schema,
	 LIBSMRAW_SEGMENT_FILE_NAMING_SCHEMA_UNKNOWN );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_glob_determine_naming_schema(
	          "1of",
	          3,
	          &naming_schema,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMRAW_TEST_ASSERT_EQUAL_UINT8(
	 "naming_schema",
	 naming_schema,
	 LIBSMRAW_SEGMENT_FILE_NAMING_SCHEMA_UNKNOWN );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libsmraw_glob_determine_naming_schema(
	          "zz",
	          2,
	          &naming_schema,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	SMRAW_TEST_ASSERT_EQUAL_UINT8(
	 "naming_schema",
	 naming_schema,
	 LIBSMRAW_SEGMENT_FILE_NAMING_SCHEMA_UNKNOWN );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libsmraw_glob_determine_naming_schema(
	          NULL,
	          3,
	          &naming_schema,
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

	result = libsmraw_glob_determine_naming_schema(
	          "raw",
	          (size_t) SSIZE_MAX + 1,
	          &naming_schema,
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

	result = libsmraw_glob_determine_naming_schema(
	          "raw",
	          3,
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

#endif /* defined( __GNUC__ ) && !defined( LIBSMRAW_DLL_IMPORT ) */

/* Tests the libsmraw_glob and libsmraw_glob_free functions
 * Returns 1 if successful or 0 if not
 */
int smraw_test_glob(
     void )
{
	FILE *file_stream        = NULL;
	libcerror_error_t *error = NULL;
	char **filenames         = NULL;
	int number_of_filenames  = 0;
	int result               = 0;

	/* Test error cases for libsmraw_glob
	 */
	result = libsmraw_glob(
	          NULL,
	          4,
	          &filenames,
	          &number_of_filenames,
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

	result = libsmraw_glob(
	          "test",
	          0,
	          &filenames,
	          &number_of_filenames,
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

	result = libsmraw_glob(
	          "test",
	          (size_t) SSIZE_MAX + 1,
	          &filenames,
	          &number_of_filenames,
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

	result = libsmraw_glob(
	          "test",
	          4,
	          NULL,
	          &number_of_filenames,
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

	filenames = (char **) 0x12345678UL;

	result = libsmraw_glob(
	          "test",
	          4,
	          &filenames,
	          &number_of_filenames,
	          &error );

	filenames = NULL;

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libsmraw_glob(
	          "test",
	          4,
	          &filenames,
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

	/* Test nonexistent file
	 */
	result = libsmraw_glob(
	          "nonexistent_smraw_test_glob_file",
	          32,
	          &filenames,
	          &number_of_filenames,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "filenames",
	 filenames );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "number_of_filenames",
	 number_of_filenames,
	 0 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case with a created file
	 */
	file_stream = file_stream_open(
	               "smraw_test_support_glob.raw",
	               FILE_STREAM_OPEN_WRITE );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	file_stream_close(
	 file_stream );

	file_stream = NULL;

	result = libsmraw_glob(
	          "smraw_test_support_glob",
	          23,
	          &filenames,
	          &number_of_filenames,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "filenames",
	 filenames );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "number_of_filenames",
	 number_of_filenames,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases for libsmraw_glob_free
	 */
	result = libsmraw_glob_free(
	          NULL,
	          1,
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

	result = libsmraw_glob_free(
	          filenames,
	          -1,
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
	result = libsmraw_glob_free(
	          filenames,
	          number_of_filenames,
	          &error );

	filenames = NULL;

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( filenames != NULL )
	{
		libsmraw_glob_free(
		 filenames,
		 number_of_filenames,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libsmraw_glob_wide and libsmraw_glob_wide_free functions
 * Returns 1 if successful or 0 if not
 */
int smraw_test_glob_wide(
     void )
{
	FILE *file_stream        = NULL;
	libcerror_error_t *error = NULL;
	wchar_t **filenames      = NULL;
	int number_of_filenames  = 0;
	int result               = 0;

	/* Test error cases for libsmraw_glob_wide
	 */
	result = libsmraw_glob_wide(
	          NULL,
	          4,
	          &filenames,
	          &number_of_filenames,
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

	result = libsmraw_glob_wide(
	          L"test",
	          0,
	          &filenames,
	          &number_of_filenames,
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

	result = libsmraw_glob_wide(
	          L"test",
	          (size_t) SSIZE_MAX + 1,
	          &filenames,
	          &number_of_filenames,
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

	result = libsmraw_glob_wide(
	          L"test",
	          4,
	          NULL,
	          &number_of_filenames,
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

	filenames = (wchar_t **) 0x12345678UL;

	result = libsmraw_glob_wide(
	          L"test",
	          4,
	          &filenames,
	          &number_of_filenames,
	          &error );

	filenames = NULL;

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libsmraw_glob_wide(
	          L"test",
	          4,
	          &filenames,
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

	/* Test regular case with a created file
	 */
	file_stream = file_stream_open(
	               "smraw_test_support_glob_wide.raw",
	               FILE_STREAM_OPEN_WRITE );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	file_stream_close(
	 file_stream );

	file_stream = NULL;

	result = libsmraw_glob_wide(
	          L"smraw_test_support_glob_wide",
	          28,
	          &filenames,
	          &number_of_filenames,
	          &error );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	SMRAW_TEST_ASSERT_IS_NOT_NULL(
	 "filenames",
	 filenames );

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "number_of_filenames",
	 number_of_filenames,
	 1 );

	SMRAW_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases for libsmraw_glob_wide_free
	 */
	result = libsmraw_glob_wide_free(
	          NULL,
	          1,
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

	result = libsmraw_glob_wide_free(
	          filenames,
	          -1,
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
	result = libsmraw_glob_wide_free(
	          filenames,
	          number_of_filenames,
	          &error );

	filenames = NULL;

	SMRAW_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( filenames != NULL )
	{
		libsmraw_glob_wide_free(
		 filenames,
		 number_of_filenames,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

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

	SMRAW_TEST_RUN(
	 "libsmraw_get_version",
	 smraw_test_get_version );

	SMRAW_TEST_RUN(
	 "libsmraw_get_access_flags_read",
	 smraw_test_get_access_flags_read );

	SMRAW_TEST_RUN(
	 "libsmraw_get_access_flags_read_write",
	 smraw_test_get_access_flags_read_write );

	SMRAW_TEST_RUN(
	 "libsmraw_get_access_flags_write",
	 smraw_test_get_access_flags_write );

	SMRAW_TEST_RUN(
	 "libsmraw_get_codepage",
	 smraw_test_get_codepage );

	SMRAW_TEST_RUN(
	 "libsmraw_set_codepage",
	 smraw_test_set_codepage );

#if defined( __GNUC__ ) && !defined( LIBSMRAW_DLL_IMPORT )

	SMRAW_TEST_RUN(
	 "libsmraw_glob_append_segment_file",
	 smraw_test_glob_append_segment_file );

	SMRAW_TEST_RUN(
	 "libsmraw_glob_exists_segment_file",
	 smraw_test_glob_exists_segment_file );

	SMRAW_TEST_RUN(
	 "libsmraw_glob_determine_naming_schema",
	 smraw_test_glob_determine_naming_schema );

#endif /* defined( __GNUC__ ) && !defined( LIBSMRAW_DLL_IMPORT ) */

	SMRAW_TEST_RUN(
	 "libsmraw_glob",
	 smraw_test_glob );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	SMRAW_TEST_RUN(
	 "libsmraw_glob_wide",
	 smraw_test_glob_wide );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

