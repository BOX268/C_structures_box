
#include "csb_array.h"
#include "csb_array_typed_wrapper.h"
#include "csb_array_view.h"
#include "csb_array_view_typed_wrapper.h"
#include "csb_definitions.h"
#include <string.h>

#undef NDEBUG
#include <assert.h>

#include <malloc.h>
#include <memory.h>
#include <stdio.h>

struct datapoint
{
	int val;
};

CSB_ARRAY_TYPED_DEC(int, int);
CSB_ARRAY_TYPED_DEF(int, int);

CSB_ARRAY_TYPED_DEC(struct datapoint, datapoint);
CSB_ARRAY_TYPED_DEF(struct datapoint, datapoint);

void print_array(struct csb_array *array)
{
	for (unsigned int i = 0; i < csb_array_get_size(array); i++)
	{
		printf(" %i", ((int *)csb_array_get_data(array))[i]);
	}
	printf("\n");
}

void print_array_view(struct csb_array_view *array)
{
	for (unsigned int i = 0; i < csb_array_view_get_size(array); i++)
	{
		printf(" %i", ((int *)csb_array_view_get_data(array))[i]);
	}
	printf("\n");
}

int main()
{
	printf("STARTING ARRAY VIEW TESTS\n\n");

	int mem[5];
	struct csb_array_view view = csb_array_view_init(mem, sizeof(int), 5);

	assert(csb_array_view_get_memory_size(&view) == 5);

	const int *bufptr = (const int *)csb_array_view_get_at(&view, 0);
	int buf;

	assert(bufptr == NULL);

	enum csb_err err = CSB_ERR_NONE;
	for (int i = 0; (cb_uint)i < csb_array_view_get_memory_size(&view); i++)
	{
		err = csb_array_view_append_head(&view, &i);
		assert(err == CSB_ERR_NONE);
	}

	for (cb_uint i = 0; i < csb_array_view_get_memory_size(&view); i++)
	{
		bufptr = (const int *)csb_array_view_get_at(&view, i);
		assert(bufptr != NULL);

		buf = *bufptr;
		assert(buf == 4 - (int)i);
	}

	buf = 8;
	err = csb_array_view_append_head(&view, &buf);
	assert(err == CSB_ERR_OUT_OF_MEMORY);

	err = csb_array_view_del_at(&view, 0);
	assert(err == CSB_ERR_NONE);

	bufptr = csb_array_view_get_head(&view);
	assert(bufptr != NULL);
	buf = *bufptr;
	assert(buf == 3);

	err = csb_array_view_del_at(&view, 2);
	assert(err == CSB_ERR_NONE);

	bufptr = csb_array_view_get_at(&view, 2);
	assert(bufptr != NULL);
	buf = *bufptr;
	assert(buf == 0);

	err = csb_array_view_del_tail(&view);
	assert(err == CSB_ERR_NONE);

	bufptr = csb_array_view_get_at(&view, 2);
	assert(bufptr == NULL);


	printf("FINISHED ARRAY VIEW TESTS\n\n");



	printf("STARTING ARRAY TESTS\n\n");

	struct csb_array array = csb_array_init(sizeof(int), &malloc, &free);

	err = csb_array_reserve(&array, 2);
	assert(err == CSB_ERR_NONE);
	assert(csb_array_get_memory_size(&array) == 2);

	buf = 2;
	err = csb_array_append_tail(&array, &buf);
	print_array(&array);

	assert(err == CSB_ERR_NONE);
	assert(((int *)csb_array_get_data(&array))[0] == 2);

	buf = 3;
	csb_array_append_tail(&array, &buf);
	print_array(&array);

	assert(csb_array_get_size(&array) == 2);
	assert(((int *)csb_array_get_data(&array))[1] == 3);

	buf = 4;
	csb_array_append_head(&array, &buf);
	print_array(&array);

	assert(csb_array_get_size(&array) == 3);
	assert(((int *)csb_array_get_data(&array))[0] == 4);

	buf = 5;
	csb_array_append_at(&array, &buf, 2);
	print_array(&array);

	assert(csb_array_get_size(&array) == 4);
	assert(((int *)csb_array_get_data(&array))[2] == 5);
	assert(((int *)csb_array_get_data(&array))[3] == 3);

	int data = *(int *)csb_array_get_at(&array, 2);

	assert(data == 5);

	data = *(int *)csb_array_get_head(&array);
	assert(data == 4);
	data = *(int *)csb_array_get_tail(&array);
	assert(data == 3);

	csb_array_dealloc(&array);
	assert(csb_array_get_data(&array) == NULL);

	printf("FINISHED ARRAY TESTS\n\n");



	printf("STARTING TYPED ARRAY TESTS\n\n");

	struct csb_array_int typed_array =
		csb_array_typed_init(sizeof(int), &malloc, &free);

	csb_array_int_reserve(&typed_array, 2);

	assert(csb_array_int_get_size(&typed_array) == 0);
	assert(csb_array_int_get_memory_size(&typed_array) == 2);

	buf = 2;
	csb_array_int_append_tail(&typed_array, &buf);
	print_array(&(typed_array.nested));

	assert(csb_array_int_get_size(&typed_array) == 1);
	assert(((int *)csb_array_get_data(&typed_array.nested))[0] == 2);

	buf = 3;
	csb_array_int_append_tail(&typed_array, &buf);
	print_array(&(typed_array.nested));

	assert(csb_array_int_get_size(&typed_array) == 2);
	assert(((int *)csb_array_get_data(&typed_array.nested))[1] == 3);

	buf = 4;
	csb_array_int_append_head(&typed_array, &buf);
	print_array(&(typed_array.nested));

	assert(csb_array_int_get_size(&typed_array) == 3);
	assert(((int *)csb_array_get_data(&typed_array.nested))[0] == 4);

	buf = 5;
	csb_array_int_append_at(&typed_array, &buf, 2);
	print_array(&(typed_array.nested));

	assert(csb_array_int_get_size(&typed_array) == 4);
	assert(((int *)csb_array_get_data(&typed_array.nested))[2] == 5);
	assert(((int *)csb_array_get_data(&typed_array.nested))[3] == 3);

	data = *(int *)csb_array_int_get_at(&typed_array, 2);

	assert(data == 5);

	data = *(int *)csb_array_int_get_head(&typed_array);
	assert(data == 4);
	data = *(int *)csb_array_int_get_tail(&typed_array);
	assert(data == 3);

	struct csb_array_datapoint array_datapoints = csb_array_typed_init(sizeof(struct datapoint), &malloc, &free);
	assert(csb_array_datapoint_is_valid(&array_datapoints));

	// csb_array_int_dealloc(&typed_array);
	// csb_array_datapoint_dealloc(&array_datapoints);
	// assert(csb_array_get_data(&typed_array.nested) == NULL);
	// assert(array_datapoints.nested._data == NULL);

	printf("FINISHED TYPED ARRAY TESTS\n\n");

	return 0;
}
