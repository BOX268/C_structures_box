#include "csb_union_tree.h"
#include "csb_array_view_types.h"
#include "csb_definitions.h"
#include <stdio.h>

#define CSB_UNION_FIND_PATH_FLATTENING

#define __return_err_if(condition, err)                                        \
	if (condition)                                                             \
	{                                                                          \
		csb_union_tree_err_callback(self, err);                                \
		return err;                                                            \
	}

enum csb_err _csb_union_tree_set_parent(struct csb_union_tree *self, cb_uint x,
										cb_uint parent)
{
	cb_uint *parent_ptr = csb_array_view_uint_get_at_mut(&self->parents, x);
	__return_err_if(parent_ptr == NULL, CSB_ERR_ACCESS_OUT_OF_BOUNDS);

	*parent_ptr = parent;

	return CSB_ERR_NONE;
}

int csb_union_tree_is_valid(const struct csb_union_tree *self)
{
	int valid = self != NULL;
	if (!valid) return valid;
	valid = csb_array_view_uint_is_valid(&self->parents) &&
			csb_array_view_uint_is_valid(&self->rank);
	if (!valid) return valid;
	valid = csb_array_view_uint_get_size(&self->parents) ==
			csb_array_view_uint_get_size(&self->rank);
	return valid;
}

enum csb_err csb_union_tree_clear(struct csb_union_tree *self)
{
	cb_uint *ptr;
	for (cb_uint i = 0; i < csb_array_view_uint_get_size(&self->parents); i++)
	{
		// each element is its own root
		ptr = csb_array_view_uint_get_at_mut(&self->parents, i);
		*ptr = i;
	}
	for (cb_uint i = 0; i < csb_array_view_uint_get_size(&self->parents); i++)
	{
		// all ranks starts at zero
		ptr = csb_array_view_uint_get_at_mut(&self->rank, i);
		*ptr = (cb_uint)0;
	}
	return CSB_ERR_NONE;
}

cb_uint csb_union_tree_get_size(const struct csb_union_tree *self)
{
	if (self == NULL) return 0;
	return csb_array_view_uint_get_size(&self->parents);
}

enum csb_err csb_union_tree_unite(struct csb_union_tree *self, cb_uint x,
								  cb_uint y)
{
	// fetch the root node of each element

	enum csb_err err;
	cb_uint x_tree_root;
	err = csb_union_tree_get_set_of(self, x, &x_tree_root);
	__return_err_if(err != CSB_ERR_NONE, err);

	cb_uint y_tree_root;
	err = csb_union_tree_get_set_of(self, y, &y_tree_root);
	__return_err_if(err != CSB_ERR_NONE, err);

	// if the two already share a root, there is nothing to do
	if (x_tree_root == y_tree_root) return CSB_ERR_NONE;

	// to minimize the overall height of the merged tree,
	// we put the deeper tree under the shallower tree
	// (but rank is only an upper bound on the height of the element,
	// not an exact measure)
	cb_uint *x_rank = csb_array_view_uint_get_at_mut(&self->rank, x);
	__return_err_if(x_rank == NULL, CSB_ERR_ACCESS_OUT_OF_BOUNDS);
	cb_uint *y_rank = csb_array_view_uint_get_at_mut(&self->rank, y);
	__return_err_if(y_rank == NULL, CSB_ERR_ACCESS_OUT_OF_BOUNDS);

	if (*x_rank < *y_rank) { _csb_union_tree_set_parent(self, x, y); }
	else if (*x_rank > *y_rank) { _csb_union_tree_set_parent(self, y, x); }
	else
	{
		_csb_union_tree_set_parent(self, y, x);
		*y_rank += 1;
	}

	return CSB_ERR_NONE;
}

enum csb_err csb_union_tree_get_set_of(struct csb_union_tree *self, cb_uint x,
									   cb_uint *out)
{
	__return_err_if(self == NULL, CSB_ERR_INVALID_INPUT);
	__return_err_if(out == NULL, CSB_ERR_INVALID_INPUT);

	cb_uint current_element = x;
	cb_uint root_element;
	cb_uint *parent;

	// climb back the successive parents of x until finding a root node
	cb_uint i = 0;
	while (1)
	{
		parent =
			csb_array_view_uint_get_at_mut(&self->parents, current_element);
		__return_err_if(parent == NULL, CSB_ERR_ACCESS_OUT_OF_BOUNDS);

#ifdef CSB_UNION_FIND_PATH_HALVING

		cb_uint *parent2 =
			csb_array_view_uint_get_at_mut(&self->parents, *parent);
		__return_err_if(parent == NULL, CSB_ERR_ACCESS_OUT_OF_BOUNDS);

		*parent = *parent2;

#endif

		if (*parent == current_element)
		{
			// found the root
			root_element = *parent;
			break;
		}
		if (i >= csb_array_view_uint_get_size(&self->parents))
		{
			// time out, there is something wrong with the tree
			return CSB_ERR_WEIRD;
		}

		current_element = *parent;
		i++;
	}

#ifdef CSB_UNION_FIND_PATH_FLATTENING

	i = 0;
	while (1)
	{
		parent =
			csb_array_view_uint_get_at_mut(&self->parents, current_element);
		__return_err_if(parent == NULL, CSB_ERR_ACCESS_OUT_OF_BOUNDS);

		current_element = *parent;
		*parent = root_element;

		if (*parent == root_element)
		{
			// found the root
			break;
		}
		if (i >= csb_array_view_uint_get_size(&self->parents))
		{
			// time out, there is something wrong with the tree
			return CSB_ERR_WEIRD;
		}

		i++;
	}

#endif

	*out = root_element;

	return CSB_ERR_NONE;
}

void __attribute__((weak))
csb_union_tree_err_callback(const struct csb_union_tree *self, enum csb_err err)
{
}
