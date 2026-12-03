
#include "csb_array_view_2D.h"
#include "csb_definitions.h"

#undef NDEBUG
#include <assert.h>

#include <malloc.h>
#include <memory.h>
#include <stdio.h>

void print_array_2D_int(struct csb_array_view_2D *array)
{
	printf("\n");
	for (unsigned int x = 0; x < array->_x_size_data; x++)
	{
		printf("-");
	}
	printf("\n");
	for (unsigned int y = 0; y < array->_y_size_data; y++)
	{
		for (unsigned int x = 0; x < array->_x_size_data; x++)
		{
			int val = *(int *)csb_array_view_2D_get_at(array, x, y);
			printf(" %i", val);
		}
		printf("\n");
	}
	for (unsigned int x = 0; x < array->_x_size_data; x++)
	{
		printf("-");
	}
	printf("\n");
}

#define W 6
#define H 4

int main()
{
	printf("STARTING ARRAY VIEW TESTS\n\n");

	int mem[W*H];
	struct csb_array_view_2D view = csb_array_view_2D_init_with_data(mem, sizeof(int), W*H, W, H);

	assert(csb_array_view_base_get_memory_size(&view.base) == W*H);

	int *bufptr = (int *)csb_array_view_2D_get_at(&view, W+1, H+1);
	int buf;

	assert(bufptr == NULL);

	buf = 8;
	bufptr = (int *)csb_array_view_2D_get_at(&view, W-1, 0);
	*bufptr = buf;

	for (cb_uint y = 0; y < csb_array_view_2D_get_y_size(&view); y++)
	{
	buf = 7;
	bufptr = (int *)csb_array_view_2D_get_at(&view, 2, y);
	*bufptr = buf;
	}

	print_array_2D_int(&view);

	printf("FINISHED ARRAY VIEW TESTS\n\n");

	return 0;
}
