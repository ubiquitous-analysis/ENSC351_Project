#include "scoreLogic.h"

#include "pthread.h"
#include "stdio.h"
#include <cassert>
#include "eventSystem.h"
#include "hal/timingFunctions.h"

#define DEBUG true
EventSystem player1;
EventSystem player2;

// variables for the thread
static pthread_t id;
static bool stopThread = false;
static pthread_mutex_t myMutex = PTHREAD_MUTEX_INITIALIZER;
static void *checkAccelerometer(void *arg); 

bool isInitialized = false;

void scoreLogic_markEvent(enum event_type event, enum player eventPlayer){
    #if DEBUG
    printf("An event was detected!!\n");
    printf("The event is: %d\n",event);
    printf("the player is: %d\n", eventPlayer);
    #endif 
    switch(eventPlayer){
        case PLAYER_1:
            return player1.addEvent(event,getTimeInMs());
        case PLAYER_2:
            return player2.addEvent(event,getTimeInMs());
        default:
            printf("This line should not be reached\n");
    }
}

// start the logic thread, initialize values, creates the scoreboard objects    
void scoreLogic_init(){
    printf("scoreLogic --INITIALIZED\n");
    assert(!isInitialized);
    isInitialized = true;
    pthread_create(&id, NULL, checkAccelerometer,NULL);
    
}

static void *checkAccelerometer(void *arg){
    (void)arg;
    while (true){
        /************************************************ */
        // Logic for killing the thread
        /************************************************ */
        bool shouldKillThread;
        pthread_mutex_lock(&myMutex);
        {
            shouldKillThread = stopThread;
        }
        pthread_mutex_unlock(&myMutex);
        if(shouldKillThread){
            break;
        }
        /************************************************ */
        // Check for both players there isn't an accelerometer hit that has not been counted
        //printf("The thread checking is running!\n");
        player1.accEvaluateValues(getTimeInMs());
        player2.accEvaluateValues(getTimeInMs());
        sleepForMs(100);
    }
    return 0;
} 

void scoreLogic_cleanup(){
    printf("Score Logic - Cleanup\n");
    isInitialized = false;
    // killing the accelerometer thread
    pthread_mutex_lock(&myMutex);
    {
        stopThread = true;
    }
    pthread_mutex_unlock(&myMutex);
    
    pthread_join(id,NULL);
}

int scoreLogic_getScore(enum player scorePlayer){
    switch(scorePlayer){
        case PLAYER_1:
            return player1.getScore();
        case PLAYER_2:
            return player2.getScore();
        default:
            printf("This line should not be reached\n");
            return 0;
    }
}