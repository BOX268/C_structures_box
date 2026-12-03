#include "csb_statemachine.h"

#include "csb_definitions.h"
#include "stdlib.h"
#include <stdio.h>

enum csb_err csb_sm_switch(struct csb_sm_core *core,
						   const struct csb_sm_state *state)
{
	if (core->_state != NULL)
	{
		if (core->_state->stop != NULL) core->_state->stop(core);
	}
	core->_state = state;
	if (state == NULL) return CSB_ERR_NONE;
	if (core->_state->wake != NULL) core->_state->wake(core);

	return CSB_ERR_NONE;
}

enum csb_err csb_sm_stop(struct csb_sm_core *core)
{ return csb_sm_switch(core, NULL); }

enum csb_err csb_sm_update(struct csb_sm_core *core)
{
	const struct csb_sm_state *state = core->_state;
	if (state == NULL) return CSB_ERR_NONE;
	if (state->run != NULL) state->run(core);
	return CSB_ERR_NONE;
}

int csb_sm_is_busy(struct csb_sm_core *core)
{
	if (core == NULL) return 0;
	return core->_state != NULL;
}
