#include "csb_array_view.h"
#include "csb_array.h"
#include "csb_array_view_base.h"
#include "csb_definitions.h"

#include <memory.h>
#include <stdio.h>
#include <string.h>

#define __return_err_if(condition, err)                                        \
	if (condition)                                                             \
	{                                                                          \
		csb_array_view_err_callback(self, err);                                \
		return err;                                                            \
	}

#define __return_val_callback_err_if(condition, val, err)                      \
	if (condition)                                                             \
	{                                                                          \
		csb_array_view_err_callback(self, err);                                \
		return val;                                                            \
	}

#define __array_index_access(array, type_size, index)                          \
	(array + (type_size * (index)))

#define __nullcheck(return_val)                                                \
	if (__builtin_expect((self == NULL), 0)) { return return_val; }

int csb_array_view_is_valid(const struct csb_array_view *self)
{
	if (self == NULL) return 0;
	return csb_array_view_base_is_valid(&self->_base);
}

void *csb_array_view_get_data(const struct csb_array_view *self)
{ __nullcheck(0) return self->_base._data; }

inline cb_uint _csb_array_view_get_size(const struct csb_array_view *self)
{ return self->_size_data; }

cb_uint csb_array_view_get_size(const struct csb_array_view *self)
{ __nullcheck(0) else return _csb_array_view_get_size(self); }

cb_uint _csb_array_view_get_memory_size(const struct csb_array_view *self)
{ return self->_base._size_allocation; }

cb_uint csb_array_view_get_memory_size(const struct csb_array_view *self)
{ __nullcheck(0) else return _csb_array_view_get_memory_size(self); }

inline enum csb_err _csb_array_view_set_size(struct csb_array_view *self,
											 cb_uint size)
{
	self->_size_data = size;
	return CSB_ERR_NONE;
}

enum csb_err csb_array_view_set_size(struct csb_array_view *self, cb_uint size)
{
	__nullcheck(CSB_ERR_INVALID_STRUCT) __return_err_if(
		size > self->_base._size_allocation, CSB_ERR_OUT_OF_MEMORY);
	return _csb_array_view_set_size(self, size);
}

enum csb_err csb_array_view_add_size(struct csb_array_view *self, cb_uint size)
{
	__nullcheck(CSB_ERR_INVALID_STRUCT);
	cb_uint current_size = self->_size_data;
	__return_err_if(current_size + size > self->_base._size_allocation,
					CSB_ERR_OUT_OF_MEMORY);
	return _csb_array_view_set_size(self, current_size + size);
}

enum csb_err csb_array_view_substract_size(struct csb_array_view *self,
										   cb_uint size)
{
	__nullcheck(CSB_ERR_INVALID_STRUCT);
	cb_uint current_size = self->_size_data;
	__return_err_if(current_size - size > self->_base._size_allocation,
					CSB_ERR_OUT_OF_MEMORY);
	return csb_array_view_set_size(self, csb_array_view_get_size(self) - size);
}

enum csb_err csb_array_view_shift_left_after(struct csb_array_view *self,
											 cb_uint starting_at,
											 cb_uint offset)
{
	__nullcheck(CSB_ERR_INVALID_STRUCT);

	for (cb_uint i = starting_at + offset; i < self->_size_data; i++)
	{
		memcpy(__array_index_access(self->_base._data,
									self->_base._element_size, i - offset),
			   __array_index_access(self->_base._data,
									self->_base._element_size, i),
			   self->_base._element_size);
	}

	return CSB_ERR_NONE;
}

enum csb_err csb_array_view_shift_left_before(struct csb_array_view *self,
											  cb_uint ending_at, cb_uint offset)
{
	__nullcheck(CSB_ERR_INVALID_STRUCT);

	for (cb_uint i = 0 + offset; i < ending_at; i++)
	{
		memcpy(__array_index_access(self->_base._data,
									self->_base._element_size, i - offset),
			   __array_index_access(self->_base._data,
									self->_base._element_size, i),
			   self->_base._element_size);
	}

	return CSB_ERR_NONE;
}

enum csb_err csb_array_view_shift_right(struct csb_array_view *self,
										cb_uint starting_at, cb_uint offset)
{
	__nullcheck(CSB_ERR_INVALID_STRUCT);

	for (cb_uint i = self->_size_data - 1; i >= starting_at + offset; i--)
	{
		memcpy(__array_index_access(self->_base._data,
									self->_base._element_size, i),
			   __array_index_access(self->_base._data,
									self->_base._element_size, i - offset),
			   self->_base._element_size);
	}

	return CSB_ERR_NONE;
}

enum csb_err csb_array_view_shift_right_grow(struct csb_array_view *self,
											 cb_uint starting_at,
											 cb_uint offset)
{
	__nullcheck(CSB_ERR_INVALID_STRUCT);
	__return_err_if(self->_size_data + offset > self->_base._size_allocation,
					CSB_ERR_OUT_OF_MEMORY);

	self->_size_data += offset;

	csb_array_view_shift_right(self, starting_at, offset);

	return CSB_ERR_NONE;
}

enum csb_err csb_array_view_append_at(struct csb_array_view *self, void *value,
									  cb_uint index)
{
	__nullcheck(CSB_ERR_INVALID_STRUCT);
	__return_err_if(index > self->_size_data, CSB_ERR_ACCESS_OUT_OF_BOUNDS);
	__return_err_if(_csb_array_view_get_size(self) + 1 >
						_csb_array_view_get_memory_size(self),
					CSB_ERR_OUT_OF_MEMORY);

	csb_array_view_shift_right_grow(self, index, 1);
	memcpy(__array_index_access(self->_base._data, self->_base._element_size,
								index),
		   value, self->_base._element_size);

	return CSB_ERR_NONE;
}

enum csb_err csb_array_view_append_head(struct csb_array_view *self,
										void *value)
{ return csb_array_view_append_at(self, value, 0); }

enum csb_err csb_array_view_append_tail(struct csb_array_view *self,
										void *value)
{
	__nullcheck(CSB_ERR_INVALID_STRUCT);
	__return_err_if(self->_size_data + 1 > self->_base._size_allocation,
					CSB_ERR_OUT_OF_MEMORY);

	memcpy(__array_index_access(self->_base._data, self->_base._element_size,
								csb_array_view_get_size(self)),
		   value, self->_base._element_size);

	self->_size_data++;

	return CSB_ERR_NONE;
}

const void *csb_array_view_get_at(const struct csb_array_view *self,
								  cb_uint index)
{
	__nullcheck(NULL);
	__return_val_callback_err_if(index >= csb_array_view_get_size(self), NULL,
								 CSB_ERR_ACCESS_OUT_OF_BOUNDS);

	return __array_index_access(self->_base._data, self->_base._element_size,
								index);
}

const void *csb_array_view_get_head(const struct csb_array_view *self)
{ return csb_array_view_get_at(self, 0); }

const void *csb_array_view_get_tail(const struct csb_array_view *self)
{ return csb_array_view_get_at(self, csb_array_view_get_size(self) - 1); }

void *csb_array_view_get_at_mut(struct csb_array_view *self, cb_uint index)
{
#ifdef DEBUG
	__return_val_callback_err_if(!csb_array_view_is_valid(self), NULL,
								 CSB_ERR_INVALID_STRUCT);
#endif
	__return_val_callback_err_if(index >= csb_array_view_get_size(self), NULL,
								 CSB_ERR_ACCESS_OUT_OF_BOUNDS);

	return __array_index_access(self->_base._data, self->_base._element_size,
								index);
}

void *csb_array_view_get_head_mut(struct csb_array_view *self)
{ return csb_array_view_get_at_mut(self, 0); }

void *csb_array_view_get_tail_mut(struct csb_array_view *self)
{ return csb_array_view_get_at_mut(self, csb_array_view_get_size(self) - 1); }

enum csb_err csb_array_view_del_at(struct csb_array_view *self, cb_uint index)
{
	__return_err_if(index >= csb_array_view_get_size(self),
					CSB_ERR_ACCESS_OUT_OF_BOUNDS);

	enum csb_err err;
	if (index != csb_array_view_get_size(self))
	{
		err = csb_array_view_shift_left_after(self, index, 1);
		__return_err_if(err != CSB_ERR_NONE, err);
	}
	err = csb_array_view_substract_size(self, 1);
	__return_err_if(err != CSB_ERR_NONE, err);
	return CSB_ERR_NONE;
}

enum csb_err csb_array_view_del_head(struct csb_array_view *self)
{ return csb_array_view_del_at(self, 0); }

enum csb_err csb_array_view_del_tail(struct csb_array_view *self)
{
	__return_err_if(csb_array_view_get_size(self) == 0,
					CSB_ERR_ACCESS_OUT_OF_BOUNDS);

	enum csb_err err;
	err = csb_array_view_substract_size(self, 1);
	__return_err_if(err != CSB_ERR_NONE, err);
	return CSB_ERR_NONE;
}

void __attribute__((weak))
csb_array_view_err_callback(const struct csb_array_view *self, enum csb_err err)
{ return; }
