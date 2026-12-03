#ifndef __CSB_ARRAY_H
#define __CSB_ARRAY_H

#include "csb_array_view.h"
#include "csb_definitions.h"

struct csb_array
{
	// array view
	struct csb_array_view _view;

	// allocator method
	void *(*_alloc)(unsigned long size);
	// free method
	void (*_dealloc)(void *ptr);
};

// INITIALISER DEF HEAD

#define csb_array_init(element_size, allocator, deallocator)                   \
	{._view = csb_array_view_init(NULL, element_size, 0),                      \
	 ._alloc = allocator,                                                      \
	 ._dealloc = deallocator}

// INITIALISER DEF TAIL

// this comment is used as a marker, do not remove
// FUNC DEF HEAD

int csb_array_is_valid(const struct csb_array *self);

void* csb_array_get_data(const struct csb_array *self);

/**
 * Deallocates any memory currently used by the array
 */
enum csb_err csb_array_dealloc(struct csb_array *self);

cb_uint csb_array_get_size(const struct csb_array *self);

cb_uint csb_array_get_memory_size(const struct csb_array *self);

/**
 * Makes sure the array has at exactly this amount of
 * slots allocated in total.
 */
enum csb_err csb_array_set_memory_size(struct csb_array *self, cb_uint size);

/**
 * Makes sure the array has at least this amount of
 * slots allocated in total.
 */
enum csb_err csb_array_reserve(struct csb_array *self, cb_uint size);

/**
 * Resize the valid data area of the array.
 * Will reserve more memory if necessary.
 */
enum csb_err csb_array_resize(struct csb_array *self, cb_uint size);

/**
 * Attempts to at least double the allocated memory of the array.
 */
enum csb_err _csb_array_grow_if_less(struct csb_array *self, cb_uint min_mem);

/**
 * All the data is shifted to the left starting at index starting_at included.
 * All elements within offset of starting_at are destroyed.
 * The elements within offset of the end are left as-is.
 * Only use this function if you intend to write into the freed space.
 */
enum csb_err csb_array_shift_left(struct csb_array *self, cb_uint starting_at,
						  cb_uint offset);

enum csb_err csb_array_shift_right(struct csb_array *self, cb_uint starting_at,
						   cb_uint offset);

enum csb_err csb_array_shift_right_grow(struct csb_array *self, cb_uint starting_at,
						   cb_uint offset);

enum csb_err csb_array_append_at(struct csb_array *self, void *value, cb_uint index);

enum csb_err csb_array_append_head(struct csb_array *self, void *value);

enum csb_err csb_array_append_tail(struct csb_array *self, void *value);

const void *csb_array_get_at(const struct csb_array *self, cb_uint index);

const void *csb_array_get_head(const struct csb_array *self);

const void *csb_array_get_tail(const struct csb_array *self);

void *csb_array_get_at_mut(struct csb_array *self, cb_uint index);

void *csb_array_get_head_mut(struct csb_array *self);

void *csb_array_get_tail_mut(struct csb_array *self);

enum csb_err csb_array_del_at(struct csb_array *self, cb_uint index);
enum csb_err csb_array_del_head(struct csb_array *self);
enum csb_err csb_array_del_tail(struct csb_array *self);

// this comment is used as a marker, do not remove
// FUNC DEF TAIL

void csb_array_err_callback(const struct csb_array *self, enum csb_err err);

#endif
