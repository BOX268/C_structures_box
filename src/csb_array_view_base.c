#include "csb_array_view_base.h"
#include "csb_definitions.h"
#include <stdio.h>

int csb_array_view_base_is_valid(const struct csb_array_view_base *self)
{
	if (self == NULL) return 0;
	return self->_data != NULL && self->_element_size != 0;
}

cb_uint
csb_array_view_base_get_memory_size(const struct csb_array_view_base *self)
{ return self->_size_allocation; }
