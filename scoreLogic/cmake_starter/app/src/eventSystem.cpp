#include "eventSystem.h"
#include "stdio.h"
#include "hal/timingFunctions.h"
#define DEBUG true

void EventSystem::addEvent(enum event_type event, long long timeMs){
    #if DEBUG
    printf("Event being added\n");
    #endif
    switch (event) {
        case ULTRASONIC:
            eventQueue.push({ULTRASONIC,timeMs});
            latestEvent = {ULTRASONIC,timeMs};
            // check if a point should be added from the accelerometer. 
            // Then set flag to false because a new value is being added under the threshold
            accEvaluateValues(timeMs);
            #if DEBUG
            //printf("Just added Ultrasonic. The current score is %d",getScore());
            #endif
            //hasAccelHit = false;
            break;

        case ACCELEROMETER:
            // if the accelerometer tracker is false and there have been no events within Timing margin, set to true
            if (!hasAccelHit && (latestEvent.timeAddedMs + TIMING_MARGIN_MS <= timeMs)){
                #if DEBUG
                printf("Did run through the adding event line!!\n");
                #endif
                hasAccelHit = true;
                AccelerometerTag = {ACCELEROMETER,timeMs};
            }
            return;

        case BREAKBEAM:
            eventQueue.push({BREAKBEAM,timeMs});
            latestEvent = {BREAKBEAM,timeMs};
            // check if a point should be added from the accelerometer. 
            // Then set flag to false because a new value is being added under the threshold
            accEvaluateValues(timeMs);
            //hasAccelHit = false;
            return;

        case RFID:
            // this case is also nasty
            //eventQueue.push({RFID,timeMs});
            latestEvent = {RFID,timeMs};
            // check if a point should be added from the accelerometer. 
            // Then set flag to false because a new value is being added under the threshold
            accEvaluateValues(timeMs);
            hasAccelHit = false;
            rfidEvaluateValues(timeMs);
            //sleepForMs(5000);
            return;


        // add scoring for button presses!
        case INCR_BUTTON:
            player_tracked.addScore(1);
            return;
        case DECR_BUTTON:
            player_tracked.addScore(-1);
            break;

        case UNDO_BUTTON:
            player_tracked.undoScore();
            return;

        case setWIN_BUTTON:
            player_tracked.setWin();
            return;
    }
}

void EventSystem::rfidEvaluateValues(long long timeMs){
    if(latestEvent.event != RFID){
        printf("ERROR: RFID was not the latest event!\n");
        return;
    }
    if(timeOfLastAddedScore + TRIGGER_COOLDOWN >= timeMs){
        emptyQueue();
        printf("TIME OUT --- EVENT HAPPENED RECENTLY\n");
        return;
    }
    // get the first event that is within the time frame.
    while (eventQueue.size() > 0){
        eventTag frontEvent = eventQueue.front();
        #if DEBUG
        printf("the front event is: %d\n",frontEvent.event);
        printf("the time belonging to the event was: %lld\n", (timeMs - frontEvent.timeAddedMs));
        #endif
        if(frontEvent.timeAddedMs + TIMING_MARGIN_MS >= timeMs){
            switch(frontEvent.event){
                case BREAKBEAM:
                    player_tracked.setWin();
                    timeOfLastAddedScore = timeMs;
                    break;
                case ULTRASONIC:
                    player_tracked.addScore(3);
                    timeOfLastAddedScore = timeMs;
                    break;
                default:
                    printf("ERROR, THIS LINE SHOULD NOT RUN!!!\n"); // the only events in the queue when this runs should be breakbeam and ultrasonic
            }
            emptyQueue();
            return;
        }
        eventQueue.pop();
    }
    printf("No event was found!!\n");
}
// if more than MARGIN ms have passed since the last accel hit, it awards points
// does not look at the previous event, because adding events will call this function before adding them
void EventSystem::accEvaluateValues(long long timeMs){
    // check to make sure no events have happened since the accelerometer 
    if(hasAccelHit){
        //printf("The accelerometer HAS hit!!!\n");
    }
    if(hasAccelHit && (AccelerometerTag.timeAddedMs + TIMING_MARGIN_MS > timeMs)){
        //printf("HELLLO_______________________________\n");
        // if less than 500 Ms, you want to leave it alone!
        // hasAccelHit = false;
        // AccelerometerTag = {ACCELEROMETER,0};
    }
    else if(hasAccelHit && (AccelerometerTag.timeAddedMs + TIMING_MARGIN_MS <= timeMs)){
        // add the points and reset.
        printf("The adding score section has run!");
        hasAccelHit = false;
        AccelerometerTag = {ACCELEROMETER,0};
        player_tracked.addScore(1);
    }    
}

void EventSystem::emptyQueue(){
    while(eventQueue.size() > 0){
        eventQueue.pop();
    }
}