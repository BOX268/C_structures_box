#ifndef __CSB_UNION_FIND_H
#define __CSB_UNION_FIND_H

#include "csb_array_view_types.h"
#include "csb_definitions.h"

struct csb_union_tree
{
	// parent of each element
	struct csb_array_view_uint parents;
	// upper bound on the height of each element
	struct csb_array_view_uint rank;
};

#define csb_union_tree_init(parents_mem, rank_mem, elements_count)             \
	{.parents = csb_array_view_typed_init_with_data(                           \
		 parents_mem, sizeof(cb_uint), elements_count, elements_count),        \
	 .rank = csb_array_view_typed_init_with_data(                              \
		 rank_mem, sizeof(cb_uint), elements_count, elements_count)}

int csb_union_tree_is_valid(const struct csb_union_tree *self);

/**
 * Resets all contained data to prepare for a new run.
 */
enum csb_err csb_union_tree_clear(struct csb_union_tree *self);

cb_uint csb_union_tree_get_size(const struct csb_union_tree *self);

/**
 * Put element x and y in the same union.
 */
enum csb_err csb_union_tree_unite(struct csb_union_tree *self, cb_uint x,
								  cb_uint y);

enum csb_err csb_union_tree_set_parent(struct csb_union_tree *self, cb_uint x,
									   cb_uint parent);

/**
 * @returns The root node of the set of which element x belongs to.
 */
enum csb_err csb_union_tree_get_set_of(struct csb_union_tree *self, cb_uint x,
									   cb_uint *out);

void csb_union_tree_err_callback(const struct csb_union_tree *self,
								 enum csb_err err);

#endif
