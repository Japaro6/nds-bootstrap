#ifndef RA_CHAIN_H
#define RA_CHAIN_H
#include <nds/ndstypes.h>

#ifdef __cplusplus
extern "C" {
#endif

// Chooses the program started when nds-bootstrap exits, with one argument.
// Returns true if it is ready: exit(0) then starts it.
bool raChainPrepare(const char* program, const char* argument);

#ifdef __cplusplus
}
#endif

#endif
