#ifndef __CSB_ARRAY_VIEW_3D_H
#define __CSB_ARRAY_VIEW_3D_H

#include "csb_array_view_base.h"
#include "csb_definitions.h"

// elements within a same y layer are contiguous together

struct csb_array_view_3D
{
	struct csb_array_view_base base;

	cb_uint _x_size_data;
	cb_uint _y_size_data;
	cb_uint _z_size_data;
};

// INITIALISER DEF HEAD

#define csb_array_view_3D_init(data, element_size, mem_size)                   \
	{.base = csb_array_view_base_init(data, element_size, mem_size),           \
	 ._x_size_data = 0,                                                        \
	 ._y_size_data = 0,                                                        \
	 ._z_size_data = 0}

#define csb_array_view_3D_init_with_data(                                      \
	data, element_size, mem_size, data_x_size, data_y_size, data_z_size)       \
	{.base = csb_array_view_base_init(data, element_size, mem_size),           \
	 ._x_size_data = data_x_size,                                              \
	 ._y_size_data = data_y_size,                                              \
	 ._z_size_data = data_z_size}

// INITIALISER DEF TAIL

// FUNC DEF HEAD

int csb_array_view_3D_is_valid(const struct csb_array_view_3D* self);

cb_uint csb_array_view_3D_get_size(struct csb_array_view_3D *self);
cb_uint csb_array_view_3D_get_x_size(struct csb_array_view_3D *self);
cb_uint csb_array_view_3D_get_y_size(struct csb_array_view_3D *self);
cb_uint csb_array_view_3D_get_z_size(struct csb_array_view_3D *self);

const void *csb_array_view_3D_get_at(const struct csb_array_view_3D *self,
									 cb_uint x, cb_uint y, cb_uint z);

void *csb_array_view_3D_get_at_mut(struct csb_array_view_3D *self, cb_uint x,
								   cb_uint y, cb_uint z);

// FUNC DEF TAIL

void __attribute__((weak))
csb_array_view_3D_err_callback(const struct csb_array_view_3D *self,
							   enum csb_err err);

#endif
