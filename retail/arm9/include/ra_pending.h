#ifndef RA_PENDING_H
#define RA_PENDING_H
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// Adds the game to pending.txt, the list of the games that may have unlocks
// to send, and removes the games that have nothing left to send.
// Returns true if RA must be contacted before the game: its achievement set is
// missing, or a game of the list has an unlock not sent yet.
bool raSyncNeeded(const char* setPath, const char* journalPath);

#ifdef __cplusplus
}
#endif

#endif
