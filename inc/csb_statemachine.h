#ifndef __CSB_STATE_MACHINE_H
#define __CSB_STATE_MACHINE_H

#include "csb_definitions.h"

struct csb_sm_core;

typedef void (*csb_state_func)(struct csb_sm_core *core);

struct csb_sm_state
{
	csb_state_func wake;
	csb_state_func run;
	csb_state_func stop;
};

typedef void (*csb_sm_callback)(struct csb_sm_core *self);

struct csb_sm_core
{
	csb_sm_callback _on_finish;
	csb_sm_callback _on_state_switch;
	const struct csb_sm_state *_state;
};

#define csb_sm_core_init()                                                     \
	{                                                                          \
		._state = NULL,                                                        \
		._on_finish = NULL,                                                    \
		._on_state_switch = NULL,                                              \
	}

enum csb_err csb_sm_switch(struct csb_sm_core *core,
						   const struct csb_sm_state *state);

enum csb_err csb_sm_stop(struct csb_sm_core *core);

enum csb_err csb_sm_update(struct csb_sm_core *core);

int csb_sm_is_busy(struct csb_sm_core *core);

#endif
