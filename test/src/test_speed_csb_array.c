
#undef NDEBUG
#include <assert.h>

#include <malloc.h>
#include <memory.h>
#include <stdio.h>

#include "csb_array_view_typed_wrapper.h"

#define COUNT 1000000
unsigned int array[COUNT];

CSB_ARRAY_VIEW_TYPED_DEC(unsigned int, uint);
CSB_ARRAY_VIEW_TYPED_DEF(unsigned int, uint);

int main()
{
	struct csb_array_view_uint arr =
		csb_array_view_typed_init(array, sizeof(unsigned int), COUNT);

	for (unsigned int i = 0; i < COUNT; i++)
	{
		csb_array_view_uint_append_tail(&arr, &i);
	}
	for (unsigned int i = 0; i < COUNT - 1; i++)
	{
		array[i] = array[i + 1];
		unsigned int* ptr1;
		unsigned int* ptr2;
		ptr1 = csb_array_view_uint_get_at_mut(&arr, i);
		ptr2 = csb_array_view_uint_get_at_mut(&arr, i+1);
		
		*ptr1 = *ptr2;
	}
}
