#ifndef __CSB_ARRAY_VIEW_H
#define __CSB_ARRAY_VIEW_H

#include "csb_array_view_base.h"
#include "csb_definitions.h"

struct csb_array_view
{
	struct csb_array_view_base _base;
	cb_uint _size_data;
};

// INITIALISER DEF HEAD

#define csb_array_view_init(data, element_size, mem_size)                      \
	{._base = csb_array_view_base_init(data, element_size, mem_size),          \
	 ._size_data = 0}

#define csb_array_view_init_with_data(data, element_size, mem_size, data_len)  \
	{._base = csb_array_view_base_init(data, element_size, mem_size),          \
	 ._size_data = data_len}

// INITIALISER DEF TAIL

// FUNC DEF HEAD

int csb_array_view_is_valid(const struct csb_array_view *self);

void *csb_array_view_get_data(const struct csb_array_view *self);

/**
 * @return how many elements the array can contain.
 * If the pointer is null, returns 0.
 */
cb_uint csb_array_view_get_memory_size(const struct csb_array_view *self);

/**
 * @return how many valid elements the array currently has.
 * If the pointer is null, returns 0.
 */
cb_uint csb_array_view_get_size(const struct csb_array_view *self);

/**
 * Resize the valid data area of the array.
 * Produces an out-of-memory error if the requested size is bigger than the
 * memory.
 */
enum csb_err csb_array_view_set_size(struct csb_array_view *self, cb_uint size);

/**
 * Resize the valid data area of the array.
 * Produces an out-of-memory error if the requested size is bigger than the
 * memory.
 */
enum csb_err csb_array_view_add_size(struct csb_array_view *self, cb_uint size);

/**
 * Resize the valid data area of the array.
 * Produces an out-of-memory error if the requested size is bigger than the
 * memory.
 */
enum csb_err csb_array_view_substract_size(struct csb_array_view *self, cb_uint size);

/**
 * All the data is shifted to the left starting at index starting_at included.
 * All elements within offset of starting_at are destroyed.
 * The elements within offset of the end are left as-is.
 * Only use this function if you intend to write into the freed space.
 */
enum csb_err csb_array_view_shift_left(struct csb_array_view *self,
									   cb_uint starting_at, cb_uint offset);

/**
 * All the data is shifted to the left before the index starting_at included.
 * All elements within offset of the start are destroyed.
 * The elements within offset of the end are left as-is.
 * Only use this function if you intend to write into the freed space.
 */
enum csb_err csb_array_view_shift_left_after(struct csb_array_view *self,
									   cb_uint starting_at, cb_uint offset);


/**
 * All the data is shifted to the right starting at index starting_at included.
 * All elements within offset of the end are destroyed.
 * The elements within offset of starting_at are left as-is.
 * Only use this function if you intend to write into the freed space.
 */
enum csb_err csb_array_view_shift_right(struct csb_array_view *self,
										cb_uint starting_at, cb_uint offset);

/**
 * Same as csb_array_view_shift_right, except it increases the size of the
 * array, to avoid losing data.
 */
enum csb_err csb_array_view_shift_right_grow(struct csb_array_view *self,
											 cb_uint starting_at,
											 cb_uint offset);

enum csb_err csb_array_view_append_at(struct csb_array_view *self, void *value,
									  cb_uint index);

enum csb_err csb_array_view_append_head(struct csb_array_view *self,
										void *value);

enum csb_err csb_array_view_append_tail(struct csb_array_view *self,
										void *value);

const void *csb_array_view_get_at(const struct csb_array_view *self,
								  cb_uint index);

const void *csb_array_view_get_head(const struct csb_array_view *self);

const void *csb_array_view_get_tail(const struct csb_array_view *self);

void *csb_array_view_get_at_mut(struct csb_array_view *self, cb_uint index);

void *csb_array_view_get_head_mut(struct csb_array_view *self);

void *csb_array_view_get_tail_mut(struct csb_array_view *self);

enum csb_err csb_array_view_del_at(struct csb_array_view *self, cb_uint index);
enum csb_err csb_array_view_del_head(struct csb_array_view *self);
enum csb_err csb_array_view_del_tail(struct csb_array_view *self);

// FUNC DEF TAIL

void csb_array_view_err_callback(const struct csb_array_view *self,
								 enum csb_err err);

#endif
