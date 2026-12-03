#ifndef __CSB_ARRAY_2D_WRAPPER_H
#define __CSB_ARRAY_2D_WRAPPER_H

#include "csb_array.h"
#include "csb_definitions.h"

struct csb_array_2D
{
	struct csb_array _array;

	cb_uint _w;
	cb_uint _h;
};

/*
#define csb_array_2D_init_resizable(self, element_size, allocator,             \
									deallocator)                               \
	{                                                                          \
		._array = csb_array_init_resizable(self, element_size, allocator, \
										  deallocator),                        \
		._w = 0, ._h = 0 \
};
*/

#define csb_array_2D_init_fixed(self, element_size, mem_addr, width, height)   \
	{._array =                                                                 \
		 csb_array_init_fixed(self, element_size, mem_addr, width * height),   \
	 ._w = width,                                                              \
	 ._h = height};

cb_uint csb_array_2D_get_width(struct csb_array_2D *self);
cb_uint csb_array_2D_get_height(struct csb_array_2D *self);


void *csb_array_2D_get_at(struct csb_array_2D *self, cb_uint x, cb_uint y);

#endif
