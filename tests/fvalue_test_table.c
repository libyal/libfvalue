/*
 * Library table type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fvalue_test_libcerror.h"
#include "fvalue_test_libfvalue.h"
#include "fvalue_test_macros.h"
#include "fvalue_test_memory.h"
#include "fvalue_test_unused.h"

#include "../libfvalue/libfvalue_table.h"

/* Tests the libfvalue_table_initialize function
 * Returns 1 if successful or 0 if not
 */
int fvalue_test_table_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libfvalue_table_t *table        = NULL;
	int result                      = 0;

#if defined( HAVE_FVALUE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libfvalue_table_initialize(
	          &table,
	          0,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "table",
	 table );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_free(
	          &table,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "table",
	 table );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvalue_table_initialize(
	          NULL,
	          0,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	table = (libfvalue_table_t *) 0x12345678UL;

	result = libfvalue_table_initialize(
	          &table,
	          0,
	          &error );

	table = NULL;

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FVALUE_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfvalue_table_initialize with malloc failing
		 */
		fvalue_test_malloc_attempts_before_fail = test_number;

		result = libfvalue_table_initialize(
		          &table,
		          0,
		          &error );

		if( fvalue_test_malloc_attempts_before_fail != -1 )
		{
			fvalue_test_malloc_attempts_before_fail = -1;

			if( table != NULL )
			{
				libfvalue_table_free(
				 &table,
				 NULL );
			}
		}
		else
		{
			FVALUE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FVALUE_TEST_ASSERT_IS_NULL(
			 "table",
			 table );

			FVALUE_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libfvalue_table_initialize with memset failing
		 */
		fvalue_test_memset_attempts_before_fail = test_number;

		result = libfvalue_table_initialize(
		          &table,
		          0,
		          &error );

		if( fvalue_test_memset_attempts_before_fail != -1 )
		{
			fvalue_test_memset_attempts_before_fail = -1;

			if( table != NULL )
			{
				libfvalue_table_free(
				 &table,
				 NULL );
			}
		}
		else
		{
			FVALUE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FVALUE_TEST_ASSERT_IS_NULL(
			 "table",
			 table );

			FVALUE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FVALUE_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( table != NULL )
	{
		libfvalue_table_free(
		 &table,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvalue_table_free function
 * Returns 1 if successful or 0 if not
 */
int fvalue_test_table_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfvalue_table_free(
	          NULL,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libfvalue_table_empty function
 * Returns 1 if successful or 0 if not
 */
int fvalue_test_table_empty(
     void )
{
	libcerror_error_t *error = NULL;
	libfvalue_table_t *table = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libfvalue_table_initialize(
	          &table,
	          10,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "table",
	 table );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libfvalue_test_table_empty
	 */
	result = libfvalue_table_empty(
	          table,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvalue_table_empty(
	          NULL,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfvalue_table_free(
	          &table,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "table",
	 table );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( table != NULL )
	{
		libfvalue_table_free(
		 &table,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvalue_table_resize function
 * Returns 1 if successful or 0 if not
 */
int fvalue_test_table_resize(
     void )
{
	libcerror_error_t *error = NULL;
	libfvalue_table_t *table = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libfvalue_table_initialize(
	          &table,
	          10,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "table",
	 table );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libfvalue_table_resize to resize to a larger number of entries
	 */
	result = libfvalue_table_resize(
	          table,
	          35,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libfvalue_table_resize to resize to a smaller number of entries
	 */
	result = libfvalue_table_resize(
	          table,
	          4,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvalue_table_resize(
	          NULL,
	          10,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_table_resize(
	          table,
	          -10,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if INT_MAX == SSIZE_MAX

	result = libfvalue_table_resize(
	          table,
	          INT_MAX,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* INT_MAX == SSIZE_MAX */

	/* Clean up
	 */
	result = libfvalue_table_free(
	          &table,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "table",
	 table );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( table != NULL )
	{
		libfvalue_table_free(
		 &table,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvalue_table_clone function
 * Returns 1 if successful or 0 if not
 */
int fvalue_test_table_clone(
     void )
{
	libcerror_error_t *error             = NULL;
	libfvalue_table_t *destination_table = NULL;
	libfvalue_table_t *source_table      = NULL;
	int result                           = 0;

	/* Initialize test
	 */
	result = libfvalue_table_initialize(
	          &source_table,
	          10,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "source_table",
	 source_table );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfvalue_table_clone(
	          &destination_table,
	          source_table,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "destination_table",
	 destination_table );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_free(
	          &destination_table,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "destination_table",
	 destination_table );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_clone(
	          &destination_table,
	          NULL,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "destination_table",
	 destination_table );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvalue_table_clone(
	          NULL,
	          source_table,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	destination_table = (libfvalue_table_t *) 0x12345678UL;

	result = libfvalue_table_clone(
	          &destination_table,
	          source_table,
	          &error );

	destination_table = NULL;

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FVALUE_TEST_MEMORY )

	/* Test libfvalue_table_clone with malloc failing
	 */
	fvalue_test_malloc_attempts_before_fail = 0;

	result = libfvalue_table_clone(
	          &destination_table,
	          source_table,
	          &error );

	if( fvalue_test_malloc_attempts_before_fail != -1 )
	{
		fvalue_test_malloc_attempts_before_fail = -1;

		if( destination_table != NULL )
		{
			libfvalue_table_free(
			 &destination_table,
			 NULL );
		}
	}
	else
	{
		FVALUE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FVALUE_TEST_ASSERT_IS_NULL(
		 "destination_table",
		 destination_table );

		FVALUE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libfvalue_table_clone with malloc failing in libcdata_array_clone
	 */
	fvalue_test_malloc_attempts_before_fail = 1;

	result = libfvalue_table_clone(
	          &destination_table,
	          source_table,
	          &error );

	if( fvalue_test_malloc_attempts_before_fail != -1 )
	{
		fvalue_test_malloc_attempts_before_fail = -1;

		if( destination_table != NULL )
		{
			libfvalue_table_free(
			 &destination_table,
			 NULL );
		}
	}
	else
	{
		FVALUE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FVALUE_TEST_ASSERT_IS_NULL(
		 "destination_table",
		 destination_table );

		FVALUE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libfvalue_table_clone with memset failing
	 */
	fvalue_test_memset_attempts_before_fail = 0;

	result = libfvalue_table_clone(
	          &destination_table,
	          source_table,
	          &error );

	if( fvalue_test_memset_attempts_before_fail != -1 )
	{
		fvalue_test_memset_attempts_before_fail = -1;

		if( destination_table != NULL )
		{
			libfvalue_table_free(
			 &destination_table,
			 NULL );
		}
	}
	else
	{
		FVALUE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FVALUE_TEST_ASSERT_IS_NULL(
		 "destination_table",
		 destination_table );

		FVALUE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FVALUE_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfvalue_table_free(
	          &source_table,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "source_table",
	 source_table );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( destination_table != NULL )
	{
		libfvalue_table_free(
		 &destination_table,
		 NULL );
	}
	if( source_table != NULL )
	{
		libfvalue_table_free(
		 &source_table,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvalue_table_get_number_of_values function
 * Returns 1 if successful or 0 if not
 */
int fvalue_test_table_get_number_of_values(
     void )
{
	libcerror_error_t *error = NULL;
	libfvalue_table_t *table = NULL;
	int number_of_values     = 0;
	int result               = 0;

	/* Initialize test
	 */
	result = libfvalue_table_initialize(
	          &table,
	          10,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "table",
	 table );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfvalue_table_get_number_of_values(
	          table,
	          &number_of_values,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvalue_table_get_number_of_values(
	          NULL,
	          &number_of_values,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_table_get_number_of_values(
	          table,
	          NULL,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfvalue_table_free(
	          &table,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "table",
	 table );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( table != NULL )
	{
		libfvalue_table_free(
		 &table,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvalue_table_get_index_by_identifier function
 * Returns 1 if successful or 0 if not
 */
int fvalue_test_table_get_index_by_identifier(
     void )
{
	uint8_t missing_identifier[ 8 ] = { 'm', 'i', 's', 's', 'i', 'n', 'g', 0 };
	uint8_t partial_identifier[ 3 ] = { 't', 'e', 0 };
	uint8_t value_identifier[ 5 ]   = { 't', 'e', 's', 't', 0 };
	libcerror_error_t *error        = NULL;
	libfvalue_table_t *table        = NULL;
	libfvalue_value_t *value        = NULL;
	int result                      = 0;
	int value_index                 = 0;

	/* Initialize test
	 */
	result = libfvalue_table_initialize(
	          &table,
	          0,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "table",
	 table );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_type_initialize(
	          &value,
	          LIBFVALUE_VALUE_TYPE_STRING_UTF8,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_set_identifier(
	          value,
	          value_identifier,
	          5,
	          LIBFVALUE_VALUE_IDENTIFIER_FLAG_MANAGED,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_set_value(
	          table,
	          value,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	value = NULL;

	/* Test regular cases
	 */
	result = libfvalue_table_get_index_by_identifier(
	          table,
	          value_identifier,
	          5,
	          &value_index,
	          0,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "value_index",
	 value_index,
	 0 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_get_index_by_identifier(
	          table,
	          partial_identifier,
	          2,
	          &value_index,
	          LIBFVALUE_TABLE_FLAG_ALLOW_PARTIAL_MATCH,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "value_index",
	 value_index,
	 0 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_get_index_by_identifier(
	          table,
	          missing_identifier,
	          8,
	          &value_index,
	          0,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvalue_table_get_index_by_identifier(
	          NULL,
	          value_identifier,
	          5,
	          &value_index,
	          0,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_table_get_index_by_identifier(
	          table,
	          NULL,
	          5,
	          &value_index,
	          0,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_table_get_index_by_identifier(
	          table,
	          value_identifier,
	          0,
	          &value_index,
	          0,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_table_get_index_by_identifier(
	          table,
	          value_identifier,
	          (size_t) SSIZE_MAX + 1,
	          &value_index,
	          0,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_table_get_index_by_identifier(
	          table,
	          value_identifier,
	          5,
	          NULL,
	          0,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_table_get_index_by_identifier(
	          table,
	          value_identifier,
	          5,
	          &value_index,
	          0xff,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfvalue_table_free(
	          &table,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "table",
	 table );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( table != NULL )
	{
		libfvalue_table_free(
		 &table,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvalue_table_get_value_by_index function
 * Returns 1 if successful or 0 if not
 */
int fvalue_test_table_get_value_by_index(
     void )
{
	libcerror_error_t *error          = NULL;
	libfvalue_table_t *table          = NULL;
	libfvalue_value_t *value          = NULL;
	libfvalue_value_t *value_by_index = NULL;
	int result                        = 0;

	/* Initialize test
	 */
	result = libfvalue_table_initialize(
	          &table,
	          10,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "table",
	 table );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_type_initialize(
	          &value,
	          LIBFVALUE_VALUE_TYPE_STRING_UTF8,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_set_value_by_index(
	          table,
	          0,
	          value,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	value = NULL;

	/* Test regular cases
	 */
	result = libfvalue_table_get_value_by_index(
	          table,
	          0,
	          &value_by_index,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "value_by_index",
	 value_by_index );

	value_by_index = NULL;

	/* Test error cases
	 */
	result = libfvalue_table_get_value_by_index(
	          NULL,
	          0,
	          &value_by_index,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "value_by_index",
	 value_by_index );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_table_get_value_by_index(
	          table,
	          -1,
	          &value_by_index,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "value_by_index",
	 value_by_index );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_table_get_value_by_index(
	          table,
	          0,
	          NULL,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "value_by_index",
	 value_by_index );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfvalue_table_free(
	          &table,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "table",
	 table );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( table != NULL )
	{
		libfvalue_table_free(
		 &table,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvalue_table_get_value_by_identifier function
 * Returns 1 if successful or 0 if not
 */
int fvalue_test_table_get_value_by_identifier(
     void )
{
	uint8_t missing_identifier[ 8 ] = { 'm', 'i', 's', 's', 'i', 'n', 'g', 0 };
	uint8_t value_identifier[ 5 ]   = { 't', 'e', 's', 't', 0 };
	libcerror_error_t *error        = NULL;
	libfvalue_table_t *table        = NULL;
	libfvalue_value_t *stored_value = NULL;
	libfvalue_value_t *value        = NULL;
	int result                      = 0;

	/* Initialize test
	 */
	result = libfvalue_table_initialize(
	          &table,
	          0,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "table",
	 table );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_type_initialize(
	          &stored_value,
	          LIBFVALUE_VALUE_TYPE_STRING_UTF8,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_set_identifier(
	          stored_value,
	          value_identifier,
	          5,
	          LIBFVALUE_VALUE_IDENTIFIER_FLAG_MANAGED,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_set_value(
	          table,
	          stored_value,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	stored_value = NULL;

	/* Test regular cases
	 */
	result = libfvalue_table_get_value_by_identifier(
	          table,
	          value_identifier,
	          5,
	          &value,
	          0,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "value",
	 value );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	value = NULL;

	result = libfvalue_table_get_value_by_identifier(
	          table,
	          missing_identifier,
	          8,
	          &value,
	          0,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvalue_table_get_value_by_identifier(
	          NULL,
	          value_identifier,
	          5,
	          &value,
	          0,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_table_get_value_by_identifier(
	          table,
	          NULL,
	          5,
	          &value,
	          0,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_table_get_value_by_identifier(
	          table,
	          value_identifier,
	          5,
	          NULL,
	          0,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfvalue_table_free(
	          &table,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "table",
	 table );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( table != NULL )
	{
		libfvalue_table_free(
		 &table,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvalue_table_set_value_by_index function
 * Returns 1 if successful or 0 if not
 */
int fvalue_test_table_set_value_by_index(
     void )
{
	libcerror_error_t *error = NULL;
	libfvalue_table_t *table = NULL;
	libfvalue_value_t *value = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libfvalue_table_initialize(
	          &table,
	          4,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_type_initialize(
	          &value,
	          LIBFVALUE_VALUE_TYPE_STRING_UTF8,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases: initial set, setting same pointer, replacing with new value
	 */
	result = libfvalue_table_set_value_by_index(
	          table,
	          0,
	          value,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_set_value_by_index(
	          table,
	          0,
	          value,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	value = NULL;

	result = libfvalue_value_type_initialize(
	          &value,
	          LIBFVALUE_VALUE_TYPE_STRING_UTF8,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_set_value_by_index(
	          table,
	          0,
	          value,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	value = NULL;

	/* Test error cases
	 */
	result = libfvalue_table_set_value_by_index(
	          NULL,
	          0,
	          NULL,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_table_set_value_by_index(
	          table,
	          -1,
	          NULL,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_table_set_value_by_index(
	          table,
	          99,
	          NULL,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfvalue_table_free(
	          &table,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "table",
	 table );

	FVALUE_TEST_ASSERT_IS_NULL(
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
	if( table != NULL )
	{
		libfvalue_table_free(
		 &table,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvalue_table_set_value function
 * Returns 1 if successful or 0 if not
 */
int fvalue_test_table_set_value(
     void )
{
	uint8_t identifier_a[ 2 ]     = { 'a', 0 };
	uint8_t identifier_b[ 3 ]     = { 'b', 'b', 0 };
	uint8_t identifier_c[ 2 ]     = { 'c', 0 };
	libcerror_error_t *error      = NULL;
	libfvalue_table_t *table      = NULL;
	libfvalue_table_t *clone      = NULL;
	libfvalue_value_t *value      = NULL;
	libfvalue_value_t *same_value = NULL;
	int number_of_values          = 0;
	int result                    = 0;

	/* Initialize test
	 */
	result = libfvalue_table_initialize(
	          &table,
	          0,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Insert values with identifiers 'c', 'a', 'bb' to exercise identifier comparison
	 */
	result = libfvalue_value_type_initialize(
	          &value,
	          LIBFVALUE_VALUE_TYPE_STRING_UTF8,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvalue_value_set_identifier(
	          value,
	          identifier_c,
	          2,
	          LIBFVALUE_VALUE_IDENTIFIER_FLAG_MANAGED,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvalue_table_set_value(
	          table,
	          value,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	value = NULL;

	result = libfvalue_value_type_initialize(
	          &value,
	          LIBFVALUE_VALUE_TYPE_STRING_UTF8,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvalue_value_set_identifier(
	          value,
	          identifier_a,
	          2,
	          LIBFVALUE_VALUE_IDENTIFIER_FLAG_MANAGED,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvalue_table_set_value(
	          table,
	          value,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	same_value = value;
	value      = NULL;

	result = libfvalue_value_type_initialize(
	          &value,
	          LIBFVALUE_VALUE_TYPE_STRING_UTF8,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvalue_value_set_identifier(
	          value,
	          identifier_b,
	          3,
	          LIBFVALUE_VALUE_IDENTIFIER_FLAG_MANAGED,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvalue_table_set_value(
	          table,
	          value,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	value = NULL;

	/* Setting the same value pointer again should be a no-op
	 */
	result = libfvalue_table_set_value(
	          table,
	          same_value,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Replacing an existing value by identifier
	 */
	result = libfvalue_value_type_initialize(
	          &value,
	          LIBFVALUE_VALUE_TYPE_STRING_UTF8,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvalue_value_set_identifier(
	          value,
	          identifier_a,
	          2,
	          LIBFVALUE_VALUE_IDENTIFIER_FLAG_MANAGED,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvalue_table_set_value(
	          table,
	          value,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	value = NULL;

	result = libfvalue_table_get_number_of_values(
	          table,
	          &number_of_values,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "number_of_values",
	 number_of_values,
	 3 );

	/* Clone a populated table
	 */
	result = libfvalue_table_clone(
	          &clone,
	          table,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "clone",
	 clone );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_free(
	          &clone,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvalue_table_set_value(
	          NULL,
	          same_value,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_table_set_value(
	          table,
	          NULL,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Value without identifier fails inside libfvalue_table_set_value
	 */
	result = libfvalue_value_type_initialize(
	          &value,
	          LIBFVALUE_VALUE_TYPE_STRING_UTF8,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfvalue_table_set_value(
	          table,
	          value,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_value_free(
	          &value,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Clean up
	 */
	result = libfvalue_table_free(
	          &table,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "table",
	 table );

	FVALUE_TEST_ASSERT_IS_NULL(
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
	if( clone != NULL )
	{
		libfvalue_table_free(
		 &clone,
		 NULL );
	}
	if( table != NULL )
	{
		libfvalue_table_free(
		 &table,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfvalue_table_copy_from_utf8_xml_string function
 * Returns 1 if successful or 0 if not
 */
int fvalue_test_table_copy_from_utf8_xml_string(
     void )
{
	const uint8_t xml_valid[]     = "<?xml version=\"1.0\"?>\n<test_table><key_1>val1</key_1><KEY_2 attr=\"1\">val2</KEY_2><key_1>updated</key_1></test_table>\n";
	const uint8_t xml_unclosed[]  = "<test_table><open_key>abc";
	const uint8_t xml_truncated[] = "<></><abc<abc attr<";
	const uint8_t xml_tail_slash[]= "</";
	const uint8_t table_name[]    = "test_table";
	const uint8_t missing_name[]  = "other_table";
	libcerror_error_t *error      = NULL;
	libfvalue_table_t *table      = NULL;
	int number_of_values          = 0;
	int result                    = 0;

	/* Initialize test
	 */
	result = libfvalue_table_initialize(
	          &table,
	          0,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfvalue_table_copy_from_utf8_xml_string(
	          table,
	          xml_valid,
	          sizeof( xml_valid ),
	          table_name,
	          10,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_get_number_of_values(
	          table,
	          &number_of_values,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "number_of_values",
	 number_of_values,
	 2 );

	/* Section not found returns 0
	 */
	result = libfvalue_table_copy_from_utf8_xml_string(
	          table,
	          xml_valid,
	          sizeof( xml_valid ),
	          missing_name,
	          11,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Unclosed and truncated XML strings return 0 without leaking
	 */
	result = libfvalue_table_copy_from_utf8_xml_string(
	          table,
	          xml_unclosed,
	          sizeof( xml_unclosed ) - 1,
	          table_name,
	          10,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_copy_from_utf8_xml_string(
	          table,
	          xml_truncated,
	          sizeof( xml_truncated ) - 1,
	          table_name,
	          10,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_copy_from_utf8_xml_string(
	          table,
	          xml_tail_slash,
	          sizeof( xml_tail_slash ) - 1,
	          table_name,
	          10,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfvalue_table_copy_from_utf8_xml_string(
	          NULL,
	          xml_valid,
	          sizeof( xml_valid ),
	          table_name,
	          10,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_table_copy_from_utf8_xml_string(
	          table,
	          NULL,
	          sizeof( xml_valid ),
	          table_name,
	          10,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_table_copy_from_utf8_xml_string(
	          table,
	          xml_valid,
	          0,
	          table_name,
	          10,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_table_copy_from_utf8_xml_string(
	          table,
	          xml_valid,
	          (size_t) SSIZE_MAX + 1,
	          table_name,
	          10,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_table_copy_from_utf8_xml_string(
	          table,
	          xml_valid,
	          sizeof( xml_valid ),
	          NULL,
	          10,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfvalue_table_copy_from_utf8_xml_string(
	          table,
	          xml_valid,
	          sizeof( xml_valid ),
	          table_name,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FVALUE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfvalue_table_free(
	          &table,
	          &error );

	FVALUE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "table",
	 table );

	FVALUE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( table != NULL )
	{
		libfvalue_table_free(
		 &table,
		 NULL );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc FVALUE_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FVALUE_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FVALUE_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FVALUE_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FVALUE_TEST_UNREFERENCED_PARAMETER( argc )
	FVALUE_TEST_UNREFERENCED_PARAMETER( argv )

	FVALUE_TEST_RUN(
	 "libfvalue_table_initialize",
	 fvalue_test_table_initialize );

	FVALUE_TEST_RUN(
	 "libfvalue_table_free",
	 fvalue_test_table_free );

	FVALUE_TEST_RUN(
	 "libfvalue_table_empty",
	 fvalue_test_table_empty );

	FVALUE_TEST_RUN(
	 "libfvalue_table_resize",
	 fvalue_test_table_resize );

	FVALUE_TEST_RUN(
	 "libfvalue_table_clone",
	 fvalue_test_table_clone );

	FVALUE_TEST_RUN(
	 "libfvalue_table_get_number_of_values",
	 fvalue_test_table_get_number_of_values );

	FVALUE_TEST_RUN(
	 "libfvalue_table_get_index_by_identifier",
	 fvalue_test_table_get_index_by_identifier );

	FVALUE_TEST_RUN(
	 "libfvalue_table_get_value_by_index",
	 fvalue_test_table_get_value_by_index );

	FVALUE_TEST_RUN(
	 "libfvalue_table_get_value_by_identifier",
	 fvalue_test_table_get_value_by_identifier );

	FVALUE_TEST_RUN(
	 "libfvalue_table_set_value_by_index",
	 fvalue_test_table_set_value_by_index );

	FVALUE_TEST_RUN(
	 "libfvalue_table_set_value",
	 fvalue_test_table_set_value );

	FVALUE_TEST_RUN(
	 "libfvalue_table_copy_from_utf8_xml_string",
	 fvalue_test_table_copy_from_utf8_xml_string );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

