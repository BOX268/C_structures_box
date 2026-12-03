#include "csb_array_2D_wrapper.h"
#include "csb_array.h"
#include "csb_definitions.h"

cb_uint csb_array_2D_get_width(struct csb_array_2D *self)
{ return self->_w; }
cb_uint csb_array_2D_get_height(struct csb_array_2D *self)
{ return self->_h; }

void *csb_array_2D_get_at(struct csb_array_2D *self, cb_uint x, cb_uint y)
{
	return csb_array_get_at(&(self->_array), x + y * self->_w);
}
