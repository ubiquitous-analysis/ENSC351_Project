
#ifndef SCORE_LOGIC_H
#define SCORE_LOGIC_H
#include "eventEnums.h"
// This module has two event Systems - one for each player.
// The mark Event function passes the events into the appropriate player
// the module creates a thread constantly checking to make sure all the lone accelerometer readings count


// Event is mapped to the correct player, stored, and timestamped
void scoreLogic_markEvent(enum event_type event, enum player eventPlayer);

// start the accelerometer-checking thread and cleans up  
void scoreLogic_init();
void scoreLogic_cleanup();

// returns the score from the corresponding player
int scoreLogic_getScore(enum player scorePlayer);
#endif

