#ifndef __CSB_DEFINITIONS_H
#define __CSB_DEFINITIONS_H

#ifndef cb_int
#define cb_int int
#endif

#ifndef cb_uint
#define cb_uint unsigned int
#endif

enum csb_err : cb_uint
{
	CSB_ERR_NONE = 0,
	CSB_ERR_INVALID_INPUT,
	CSB_ERR_WEIRD,
	CSB_ERR_INVALID_STRUCT,
	CSB_ERR_NULL_MEM,
	CSB_ERR_CANNOT_ALLOCATE,
	CSB_ERR_OUT_OF_MEMORY,
	CSB_ERR_ACCESS_OUT_OF_BOUNDS,
};

#endif
