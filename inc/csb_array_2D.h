#ifndef __CSB_ARRAY_2D_H
#define __CSB_ARRAY_2D_H

#include "csb_array_view_2D.h"
#include "csb_definitions.h"

struct csb_array_2D
{
	// the allocated memory
	void *_data;

	// array view
	struct csb_array_view_2D _view;

	// allocator method
	void *(*_alloc)(unsigned long size);
	// free method
	void (*_dealloc)(void *ptr);

	enum csb_err _last_error;
};

// INITIALISER DEF HEAD

#define csb_array_2D_init(element_size, allocator, deallocator)                \
	{._data = NULL,                                                            \
	 ._view = csb_array_view_2D_init(NULL, element_size, 0),                   \
	 ._alloc = allocator,                                                      \
	 ._dealloc = deallocator,                                                  \
	 ._last_error = CSB_ARRAY_ERR_NONE}

// INITIALISER DEF TAIL

// this comment is used as a marker, do not remove
// FUNC DEF HEAD

cb_uint csb_array_2D_get_size(struct csb_array_2D *self);
cb_uint csb_array_2D_get_x_size(struct csb_array_2D *self);
cb_uint csb_array_2D_get_y_size(struct csb_array_2D *self);

cb_uint csb_array_2D_get_memory_size(struct csb_array_2D *self);

/**
 * Makes sure the array has at exactly this amount of
 * slots allocated in total.
 */
void csb_array_2D_set_memory_size(struct csb_array_2D *self, cb_uint size_x, cb_uint size_y);

/**
 * Makes sure the array has at least this amount of
 * slots allocated in total.
 */
void csb_array_2D_reserve(struct csb_array_2D *self, cb_uint size);

/**
 * Resize the valid data area of the array.
 * Will reserve more memory if necessary.
 */
void csb_array_2D_resize(struct csb_array_2D *self, cb_uint x_size,
						 cb_uint y_size);

/**
 * Makes sure the array has enough memory to store
 * the given 2D region.
 * If the memory allocated is insufficient, allocates a new array that
 * has exactly the correct size to hold the given min size.
 */
int _csb_array_2D_grow_if_less(struct csb_array_2D *self, cb_uint min_x_size, cb_uint min_y_size);

enum csb_err csb_array_2D_last_error_get(struct csb_array_2D *self);

void csb_array_2D_last_error_clear(struct csb_array_2D *self);

int csb_array_2D_any_error(struct csb_array_2D *self);

void *csb_array_2D_get_at(struct csb_array_2D *self, cb_uint index);

// this comment is used as a marker, do not remove
// FUNC DEF TAIL

#endif
