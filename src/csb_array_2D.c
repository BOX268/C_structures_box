#include "csb_array_2D.h"
#include "csb_array_view_2D.h"
#include "csb_definitions.h"

#include <memory.h>
#include <stdio.h>
#include <string.h>

#define __array_index_access(array, type_size, index)                          \
	(array + (type_size * (index)))

void _csb_array_2D_set_error(struct csb_array_2D *self, enum csb_err err)
{ self->_last_error = err; }

#define __err_set_and_return_if(condition, error)                              \
	if (condition)                                                             \
	{                                                                          \
		_csb_array_2D_set_error(self, error);                                  \
		return;                                                                \
	}

void _csb_array_2D_set_mem_ptr(struct csb_array_2D *self, void *mem,
							   cb_uint size_mem)
{
	self->_data = mem;
	struct csb_array_view_2D view = csb_array_view_2D_init_with_data(
		mem, self->_view._element_size, size_mem, self->_view._x_size_data,
		self->_view._y_size_data);
	self->_view = view;
}

cb_uint csb_array_2D_get_size(struct csb_array_2D *self)
{ return self->_view._x_size_data * self->_view._y_size_data; }
cb_uint csb_array_2D_get_x_size(struct csb_array_2D *self)
{ return self->_view._x_size_data; }
cb_uint csb_array_2D_get_y_size(struct csb_array_2D *self)
{ return self->_view._y_size_data; }

cb_uint csb_array_2D_get_memory_size(struct csb_array_2D *self)
{ return self->_view._size_allocation; }

int csb_array_2D_is_resizable(struct csb_array_2D *self)
{ return self != NULL && self->_alloc != NULL; }

void csb_array_2D_set_memory_size(struct csb_array_2D *self, cb_uint size_x, cb_uint size_y)
{
	__err_set_and_return_if(self == NULL, CSB_ARRAY_ERR_NULL_SELF);

	// early exit if there is nothing to do
	if (self->_view._size_allocation == ) return;

	// allocates new memory
	void *data = self->_alloc(self->_view._element_size * size);
	__err_set_and_return_if(data == NULL, CSB_ARRAY_ERR_CANNOT_ALLOCATE);

	// copy previous data if it exists
	if (self->_data != NULL)
	{
		memcpy(data, self->_data,
			   self->_view._element_size *
				   (size < self->_view._size_allocation
						? size
						: self->_view._size_allocation));
	}

	// deallocate previous memory
	self->_dealloc(self->_data);

	_csb_array_2D_set_mem_ptr(self, data, size);

	// truncate data size if necessary
	if (self->_view._size_data > self->_view._size_allocation)
		self->_view._size_data = self->_view._size_allocation;

	printf("reallocated to size %u\n", self->_view._size_allocation);
	return;
}

void csb_array_2D_reserve(struct csb_array_2D *self, cb_uint size)
{
	if (self == NULL)
	{
		_csb_array_2D_set_error(self, CSB_ARRAY_ERR_NULL_SELF);
		return;
	}
	if (self->_view._size_allocation >= size) return;

	return csb_array_2D_set_memory_size(self, size);
}

void csb_array_2D_resize(struct csb_array_2D *self, cb_uint size)
{
	if (self == NULL)
	{
		_csb_array_2D_set_error(self, CSB_ARRAY_ERR_NULL_SELF);
		return;
	}
	__err_set_and_return_if(!_csb_array_2D_grow_if_less(self, size),
							CSB_ARRAY_ERR_CANNOT_ALLOCATE);

	self->_view._size_data = size;
}

int _csb_array_2D_grow_if_less(struct csb_array_2D *self, cb_uint min_mem)
{
	if (self->_view._size_allocation < min_mem)
		csb_array_2D_reserve(self, self->_view._size_allocation * 2 < min_mem
									   ? min_mem
									   : self->_view._size_allocation * 2);
	return !csb_array_2D_any_error(self);
}

enum csb_err csb_array_2D_last_error_get(struct csb_array_2D *self)
{ return self->_last_error; }

void csb_array_2D_last_error_clear(struct csb_array_2D *self)
{ self->_last_error = CSB_ARRAY_ERR_NONE; }

int csb_array_2D_any_error(struct csb_array_2D *self)
{ return self->_last_error != CSB_ARRAY_ERR_NONE; }

void csb_array_2D_shift_left(struct csb_array_2D *self, cb_uint starting_at,
							 cb_uint offset)
{
	for (cb_uint i = starting_at + offset; i < self->_view._size_data; i++)
	{
		memcpy(__array_index_access(self->_data, self->_view._element_size, i),
			   __array_index_access(self->_data, self->_view._element_size,
									i - offset),
			   self->_view._element_size);
	}
}

void csb_array_2D_shift_right(struct csb_array_2D *self, cb_uint starting_at,
							  cb_uint offset)
{
	__err_set_and_return_if(
		!_csb_array_2D_grow_if_less(self, csb_array_2D_get_size(self) + 1),
		CSB_ARRAY_ERR_CANNOT_ALLOCATE);

	self->_view._size_data += offset;
	for (cb_uint i = self->_view._size_data - 1; i >= starting_at + offset; i--)
	{
		memcpy(__array_index_access(self->_data, self->_view._element_size, i),
			   __array_index_access(self->_data, self->_view._element_size,
									i - offset),
			   self->_view._element_size);
	}
}

void csb_array_2D_append_at(struct csb_array_2D *self, void *value,
							cb_uint index)
{
	__err_set_and_return_if(index > csb_array_2D_get_size(self),
							CSB_ARRAY_ERR_OUT_OF_BOUNDS);

	csb_array_2D_shift_right(self, index, 1);
	memcpy(__array_index_access(self->_data, self->_view._element_size, index),
		   value, self->_view._element_size);
}

void csb_array_2D_append_head(struct csb_array_2D *self, void *value)
{ csb_array_2D_append_at(self, value, 0); }

void csb_array_2D_append_tail(struct csb_array_2D *self, void *value)
{
	__err_set_and_return_if(
		!_csb_array_2D_grow_if_less(self, csb_array_2D_get_size(self) + 1),
		CSB_ARRAY_ERR_CANNOT_ALLOCATE);

	memcpy(__array_index_access(self->_data, self->_view._element_size,
								csb_array_2D_get_size(self)),
		   value, self->_view._element_size);

	self->_view._size_data++;
}

void *csb_array_2D_get_at(struct csb_array_2D *self, cb_uint index)
{
	if (index >= csb_array_2D_get_size(self))
	{
		_csb_array_2D_set_error(self, CSB_ARRAY_ERR_OUT_OF_BOUNDS);
		return NULL;
	}
	return __array_index_access(self->_data, self->_view._element_size, index);
}

void *csb_array_2D_get_head(struct csb_array_2D *self)
{ return csb_array_2D_get_at(self, 0); }

void *csb_array_2D_get_tail(struct csb_array_2D *self)
{ return csb_array_2D_get_at(self, csb_array_2D_get_size(self) - 1); }

void csb_array_2D_swap_memory(struct csb_array_2D *self, void *memory)
{
	__err_set_and_return_if(csb_array_2D_is_resizable(self),
							CSB_ARRAY_ERR_RESIZABLE);

	self->_data = memory;
}
