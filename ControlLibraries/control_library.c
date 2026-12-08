/* control_library.c -- routes the base firmware's two calls to the selected control library.
 * To add a library, see ControlLibraries/README.md. */
#include "control_library.h"
#include "kingfisher_config.h"

#if CONTROL_LIBRARY == CONTROL_LIBRARY_USLI_ATS

#include "usli_ats/ats.h"
void control_library_init(void) { ats_init(); }
void control_library_step(void) { ats_run_once(); }

#elif CONTROL_LIBRARY == CONTROL_LIBRARY_BARRACUDA_ASS

#include "barracuda_ass/barracuda_ass.h"
void control_library_init(void) { barracuda_ass_init(); }
void control_library_step(void) { barracuda_ass_run_once(); }

#else
#error "CONTROL_LIBRARY in kingfisher_config.h does not name a known control library"
#endif
