#ifndef __CSB_ARRAY_VIEW_BASE_H
#define __CSB_ARRAY_VIEW_BASE_H

#include "csb_definitions.h"

struct csb_array_view_base
{
	void *_data;
	cb_uint _element_size;
	cb_uint _size_allocation;
};

#define csb_array_view_base_init(data, element_size, mem_size)                 \
	{._data = (void *)(data),                                                  \
	 ._element_size = element_size,                                            \
	 ._size_allocation = mem_size}

/**
 * @return 1 if the view is not a null pointer,
 * has a non-zero element size and has a non null data pointer.
 */
int csb_array_view_base_is_valid(const struct csb_array_view_base *self);

/**
 * @return how many elements of size "element_size" the array
 * can contain. If the pointer is null, returns 0.
 */
cb_uint
csb_array_view_base_get_memory_size(const struct csb_array_view_base *self);

#endif
