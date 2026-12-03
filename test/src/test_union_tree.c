
#include "csb_array_view_types.h"
#include "csb_definitions.h"
#include "csb_union_tree.h"
#include <string.h>

#undef NDEBUG
#include <assert.h>

#include <malloc.h>
#include <memory.h>
#include <stdio.h>

#define ELEMENTS_COUNT 10

void _print_union_tree(const struct csb_union_tree *tree)
{
	for (cb_uint i = 0; i < csb_array_view_uint_get_size(&tree->parents); i++)
		printf("--");
	printf("\n");
	for (cb_uint i = 0; i < csb_array_view_uint_get_size(&tree->parents); i++)
	{
		printf("%1u ", i);
	}
	printf("\n");
	for (cb_uint i = 0; i < csb_array_view_uint_get_size(&tree->parents); i++)
	{
		const cb_uint *ptr;
		ptr = csb_array_view_uint_get_at(&tree->parents, i);
		assert(ptr != NULL);

		printf("%1u ", *ptr);
	}
	printf("\n");
	for (cb_uint i = 0; i < csb_array_view_uint_get_size(&tree->parents); i++)
	{
		const cb_uint *ptr;
		ptr = csb_array_view_uint_get_at(&tree->rank, i);
		assert(ptr != NULL);

		printf("%1u ", *ptr);
	}
	printf("\n");
	for (cb_uint i = 0; i < csb_array_view_uint_get_size(&tree->parents); i++)
		printf("--");
	printf("\n");
}

int main()
{
	printf("STARTING UNION TREE TESTS\n\n");

	cb_uint mem_parents[ELEMENTS_COUNT];
	cb_uint mem_rank[ELEMENTS_COUNT];

	struct csb_union_tree tree =
		csb_union_tree_init(mem_parents, mem_rank, ELEMENTS_COUNT);

	enum csb_err err;
	err = csb_union_tree_clear(&tree);
	assert(err == CSB_ERR_NONE);

	_print_union_tree(&tree);

	err = csb_union_tree_unite(&tree, 0, 1);
	assert(err == CSB_ERR_NONE);
	_print_union_tree(&tree);
	err = csb_union_tree_unite(&tree, 1, 2);
	assert(err == CSB_ERR_NONE);
	_print_union_tree(&tree);
	err = csb_union_tree_unite(&tree, 2, 4);
	assert(err == CSB_ERR_NONE);

	_print_union_tree(&tree);

	cb_uint out1, out2;
	err = csb_union_tree_get_set_of(&tree, 0, &out1);
	assert(err == CSB_ERR_NONE);
	err = csb_union_tree_get_set_of(&tree, 4, &out2);
	assert(err == CSB_ERR_NONE);

	printf("output : %u and %u\n", out1, out2);

	assert(out1 == out2);

	err = csb_union_tree_get_set_of(&tree, 3, &out2);
	assert(err == CSB_ERR_NONE);
	assert(out1 != out2);

	printf("FINISHED UNION TREE TESTS\n\n");
	return 0;
}
