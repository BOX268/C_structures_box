
#include "csb_definitions.h"
#undef NDEBUG
#include <assert.h>
#include <stdio.h>

#include "csb_statemachine.h"

// declare a custom sm, with an int stored in it for states to use
struct custome_sm
{
	// it is important the core is the first member of the struct, so they share
	// the same address
	struct csb_sm_core core;

	// the stored int
	int val;
};

const struct csb_sm_state custome_sm_count_up_to_five;

void count_up_to_ten_wake(struct csb_sm_core *core)
{ printf("count to ten start\n"); }

void count_up_to_ten_run(struct csb_sm_core *core)
{
	// convert the core to the full type
	struct custome_sm *sm = (struct custome_sm *)core;

	printf("count to ten run : %i\n", ++sm->val);
	if (sm->val >= 10) csb_sm_switch(core, &custome_sm_count_up_to_five);
}

void count_up_to_ten_stop(struct csb_sm_core *core)
{ printf("count to ten stop\n"); }

const struct csb_sm_state custome_sm_count_up_to_ten = {
	.wake = count_up_to_ten_wake,
	.run = count_up_to_ten_run,
	.stop = count_up_to_ten_stop};

void count_up_to_five_wake(struct csb_sm_core *core)
{ printf("count to five start\n"); }

void count_up_to_five_run(struct csb_sm_core *core)
{
	// convert the core to the full type
	struct custome_sm *sm = (struct custome_sm *)core;

	printf("count to five run : %i\n", ++sm->val);
	if (sm->val >= 5) csb_sm_stop(core);
}

void count_up_to_five_stop(struct csb_sm_core *core)
{ printf("count to five stop\n"); }

const struct csb_sm_state custome_sm_count_up_to_five = {
	.wake = count_up_to_five_wake,
	.run = count_up_to_five_run,
	.stop = count_up_to_five_stop};


int main()
{

	struct custome_sm sm = {.core = csb_sm_core_init(), .val = 0};

	csb_sm_switch(&sm.core, &custome_sm_count_up_to_ten);
	while (csb_sm_is_busy(&sm.core))
	{
		printf("sm update\n");
		csb_sm_update(&sm.core);
	}

	sm.val = -2;

	csb_sm_switch(&sm.core, &custome_sm_count_up_to_five);
	while (csb_sm_is_busy(&sm.core))
	{
		printf("sm update\n");
		csb_sm_update(&sm.core);
	}

	return 0;
}
