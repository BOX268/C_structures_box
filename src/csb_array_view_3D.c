#include "csb_array_view_3D.h"
#include "csb_array_view_base.h"
#include "csb_definitions.h"

#include <memory.h>
#include <stdio.h>

#define __return_err_if(condition, err)                                        \
	if (condition)                                                             \
	{                                                                          \
		csb_array_view_3D_err_callback(self, err);                             \
		return err;                                                            \
	}

#define __return_val_callback_err_if(condition, val, err)                      \
	if (condition)                                                             \
	{                                                                          \
		csb_array_view_3D_err_callback(self, err);                             \
		return val;                                                            \
	}

#define __array_index_access(array, type_size, index)                          \
	(array + (type_size * (index)))

int csb_array_view_3D_is_valid(const struct csb_array_view_3D *self)
{
	if (self == NULL) return 0;
	return csb_array_view_base_is_valid(&self->base);
}

cb_uint csb_array_view_3D_get_size(struct csb_array_view_3D *self)
{ return self->_x_size_data * self->_y_size_data * self->_z_size_data; }

cb_uint csb_array_view_3D_get_x_size(struct csb_array_view_3D *self)
{ return self->_x_size_data; }

cb_uint csb_array_view_3D_get_y_size(struct csb_array_view_3D *self)
{ return self->_y_size_data; }

cb_uint csb_array_view_3D_get_z_size(struct csb_array_view_3D *self)
{ return self->_z_size_data; }

const void *csb_array_view_3D_get_at(const struct csb_array_view_3D *self,
									 cb_uint x, cb_uint y, cb_uint z)
{
	__return_val_callback_err_if(!csb_array_view_3D_is_valid(self), NULL,
								 CSB_ERR_INVALID_STRUCT);

	__return_val_callback_err_if(x >= self->_x_size_data ||
									 y >= self->_y_size_data ||
									 z >= self->_z_size_data,
								 NULL, CSB_ERR_ACCESS_OUT_OF_BOUNDS);
	return __array_index_access(self->base._data, self->base._element_size,
								x + y * self->_x_size_data +
									z * self->_x_size_data *
										self->_y_size_data);
}

void *csb_array_view_3D_get_at_mut(struct csb_array_view_3D *self,
									 cb_uint x, cb_uint y, cb_uint z)
{
	__return_val_callback_err_if(!csb_array_view_3D_is_valid(self), NULL,
								 CSB_ERR_INVALID_STRUCT);

	__return_val_callback_err_if(x >= self->_x_size_data ||
									 y >= self->_y_size_data ||
									 z >= self->_z_size_data,
								 NULL, CSB_ERR_ACCESS_OUT_OF_BOUNDS);
	return __array_index_access(self->base._data, self->base._element_size,
								x + y * self->_x_size_data +
									z * self->_x_size_data *
										self->_y_size_data);
}

void csb_array_view_3D_err_callback(const struct csb_array_view_3D *self,
									enum csb_err err)
{
}
