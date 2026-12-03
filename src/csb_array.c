#include "csb_array.h"
#include "csb_array_view.h"
#include "csb_definitions.h"

#include <memory.h>
#include <stdio.h>
#include <string.h>

#define __return_err_if(condition, err)                                        \
	if (condition)                                                             \
	{                                                                          \
		csb_array_err_callback(self, err);                                     \
		return err;                                                            \
	}

#define __return_val_callback_err_if(condition, val, err)                      \
	if (condition)                                                             \
	{                                                                          \
		csb_array_err_callback(self, err);                                     \
		return val;                                                            \
	}

#define __array_index_access(array, type_size, index)                          \
	(array + (type_size * (index)))

void *_array_data(struct csb_array *self) { return self->_view._base._data; }

cb_uint _array_element_size(struct csb_array *self)
{ return self->_view._base._element_size; }

void _csb_array_set_mem_ptr(struct csb_array *self, void *mem, cb_uint size_mem)
{
	self->_view = (struct csb_array_view)csb_array_view_init_with_data(
		mem, self->_view._base._element_size, size_mem, self->_view._size_data);
}

int csb_array_is_valid(const struct csb_array *self)
{
	if (self == NULL) return 0;
	return self->_view._base._element_size != 0 && self->_alloc != NULL &&
		   self->_dealloc != NULL;
}

void *csb_array_get_data(const struct csb_array *self)
{
	if (self == NULL) return NULL;
	return self->_view._base._data;
}

enum csb_err csb_array_dealloc(struct csb_array *self)
{
	__return_err_if(!csb_array_is_valid(self), CSB_ERR_INVALID_STRUCT);

	self->_dealloc(self->_view._base._data);
	_csb_array_set_mem_ptr(self, NULL, 0);

	return CSB_ERR_NONE;
}

cb_uint csb_array_get_size(const struct csb_array *self)
{
	if (self == NULL) return 0;
	else return self->_view._size_data;
}

cb_uint csb_array_get_memory_size(const struct csb_array *self)
{
	if (self == NULL) return 0;
	else return self->_view._base._size_allocation;
}

enum csb_err csb_array_set_memory_size(struct csb_array *self, cb_uint size)
{
	__return_err_if(!csb_array_is_valid(self), CSB_ERR_INVALID_STRUCT);

	// early exit if there is nothing to do
	if (self->_view._base._size_allocation == size) return CSB_ERR_NONE;

	// allocates new memory
	void *data = self->_alloc(self->_view._base._element_size * size);
	__return_err_if(data == NULL, CSB_ERR_CANNOT_ALLOCATE);

	// copy previous data if it exists
	if (self->_view._base._data != NULL)
	{
		memcpy(data, self->_view._base._data,
			   self->_view._base._element_size *
				   (size < self->_view._base._size_allocation
						? size
						: self->_view._base._size_allocation));
	}

	// deallocate previous memory
	csb_array_dealloc(self);

	_csb_array_set_mem_ptr(self, data, size);

	// truncate data size if necessary
	if (self->_view._size_data > self->_view._base._size_allocation)
		self->_view._size_data = self->_view._base._size_allocation;

	return CSB_ERR_NONE;
}

enum csb_err csb_array_reserve(struct csb_array *self, cb_uint size)
{
	__return_err_if(!csb_array_is_valid(self), CSB_ERR_INVALID_STRUCT);
	if (self->_view._base._size_allocation >= size) return CSB_ERR_NONE;

	return csb_array_set_memory_size(self, size);
}

enum csb_err csb_array_resize(struct csb_array *self, cb_uint size)
{
	__return_err_if(!csb_array_is_valid(self), CSB_ERR_INVALID_STRUCT);
	enum csb_err err = _csb_array_grow_if_less(self, size);
	__return_err_if(err != CSB_ERR_NONE, err);

	self->_view._size_data = size;

	return CSB_ERR_NONE;
}

enum csb_err _csb_array_grow_if_less(struct csb_array *self, cb_uint min_mem)
{
	if (self->_view._base._size_allocation < min_mem)
		return csb_array_reserve(
			self, self->_view._base._size_allocation * 2 < min_mem
					  ? min_mem
					  : self->_view._base._size_allocation * 2);

	return CSB_ERR_NONE;
}

enum csb_err csb_array_shift_left(struct csb_array *self, cb_uint starting_at,
								  cb_uint offset)
{
	__return_err_if(!csb_array_is_valid(self), CSB_ERR_INVALID_STRUCT);
	for (cb_uint i = starting_at + offset; i < self->_view._size_data; i++)
	{
		memcpy(__array_index_access(self->_view._base._data,
									self->_view._base._element_size, i),
			   __array_index_access(self->_view._base._data,
									self->_view._base._element_size,
									i - offset),
			   self->_view._base._element_size);
	}

	return CSB_ERR_NONE;
}

enum csb_err csb_array_shift_right(struct csb_array *self, cb_uint starting_at,
								   cb_uint offset)
{
	__return_err_if(!csb_array_is_valid(self), CSB_ERR_INVALID_STRUCT);

	self->_view._size_data += offset;
	for (cb_uint i = self->_view._size_data - 1; i >= starting_at + offset; i--)
	{
		memcpy(__array_index_access(self->_view._base._data,
									self->_view._base._element_size, i),
			   __array_index_access(self->_view._base._data,
									self->_view._base._element_size,
									i - offset),
			   self->_view._base._element_size);
	}

	return CSB_ERR_NONE;
}

enum csb_err csb_array_shift_right_grow(struct csb_array *self,
										cb_uint starting_at, cb_uint offset)
{
	__return_err_if(!csb_array_is_valid(self), CSB_ERR_INVALID_STRUCT);
	enum csb_err err =
		_csb_array_grow_if_less(self, csb_array_get_size(self) + 1);
	__return_err_if(err != CSB_ERR_NONE, CSB_ERR_CANNOT_ALLOCATE);

	self->_view._size_data += offset;
	for (cb_uint i = self->_view._size_data - 1; i >= starting_at + offset; i--)
	{
		memcpy(__array_index_access(self->_view._base._data,
									self->_view._base._element_size, i),
			   __array_index_access(self->_view._base._data,
									self->_view._base._element_size,
									i - offset),
			   self->_view._base._element_size);
	}

	return CSB_ERR_NONE;
}

enum csb_err csb_array_append_at(struct csb_array *self, void *value,
								 cb_uint index)
{
	__return_err_if(!csb_array_is_valid(self), CSB_ERR_INVALID_STRUCT);
	__return_err_if(index > csb_array_get_size(self),
					CSB_ERR_ACCESS_OUT_OF_BOUNDS);

	csb_array_shift_right_grow(self, index, 1);
	memcpy(__array_index_access(_array_data(self), _array_element_size(self),
								index),
		   value, _array_element_size(self));

	return CSB_ERR_NONE;
}

enum csb_err csb_array_append_head(struct csb_array *self, void *value)
{ return csb_array_append_at(self, value, 0); }

enum csb_err csb_array_append_tail(struct csb_array *self, void *value)
{
	__return_err_if(!csb_array_is_valid(self), CSB_ERR_INVALID_STRUCT);
	enum csb_err err =
		_csb_array_grow_if_less(self, csb_array_get_size(self) + 1);
	__return_err_if(err != CSB_ERR_NONE, CSB_ERR_CANNOT_ALLOCATE);

	memcpy(__array_index_access(_array_data(self), _array_element_size(self),
								csb_array_get_size(self)),
		   value, _array_element_size(self));

	self->_view._size_data++;

	return CSB_ERR_NONE;
}

const void *csb_array_get_at(const struct csb_array *self, cb_uint index)
{
	__return_val_callback_err_if(!csb_array_is_valid(self), NULL,
								 CSB_ERR_INVALID_STRUCT);
	__return_val_callback_err_if(index >= csb_array_get_size(self), NULL,
								 CSB_ERR_ACCESS_OUT_OF_BOUNDS);

	return __array_index_access(_array_data((struct csb_array *)self),
								_array_element_size((struct csb_array *)self),
								index);
}

const void *csb_array_get_head(const struct csb_array *self)
{ return csb_array_get_at(self, 0); }

const void *csb_array_get_tail(const struct csb_array *self)
{ return csb_array_get_at(self, csb_array_get_size(self) - 1); }

void *csb_array_get_at_mut(struct csb_array *self, cb_uint index)
{
	__return_val_callback_err_if(!csb_array_is_valid(self), NULL,
								 CSB_ERR_INVALID_STRUCT);
	__return_val_callback_err_if(index >= csb_array_get_size(self), NULL,
								 CSB_ERR_ACCESS_OUT_OF_BOUNDS);

	return __array_index_access(_array_data(self), _array_element_size(self),
								index);
}

void *csb_array_get_head_mut(struct csb_array *self)
{ return csb_array_get_at_mut(self, 0); }

void *csb_array_get_tail_mut(struct csb_array *self)
{ return csb_array_get_at_mut(self, csb_array_get_size(self) - 1); }

enum csb_err csb_array_del_at(struct csb_array *self, cb_uint index)
{ return csb_array_view_del_at(&self->_view, index); }
enum csb_err csb_array_del_head(struct csb_array *self)
{ return csb_array_view_del_head(&self->_view); }
enum csb_err csb_array_del_tail(struct csb_array *self)
{ return csb_array_view_del_tail(&self->_view); }

void __attribute__((weak)) csb_array_err_callback(const struct csb_array *self,
												  enum csb_err err)
{
}
