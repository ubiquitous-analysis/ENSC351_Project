#ifndef EVENT_SYSTEM
#define EVENT_SYSTEM
#include "eventEnums.h"
#include "hal/player.h"
#include <queue>

struct eventTag{
    enum event_type event;
    long long timeAddedMs;
    
};

// This class has a player, and a queue to keep track of events. An event can be added to the class,
// with a timestamp. Every time an RFID tag is detected, the first chronilogical event that happened within
// the margin is used to award points. 
// the "accelEvaluateValues" function needs to be called regurlarly ~half of timing margin, and it checks
// whether an accerometer reading has had enough margin, both before and after to get a point.

#define TIMING_MARGIN_MS 2000
#define TRIGGER_COOLDOWN 50000
class EventSystem{
    public: 
    // adds the event and the time it happened
    void addEvent(enum event_type event, long long timeMs);

    //must be called externally with lower period than TIMING_MARGIN_MS
    // checks if the accerometer flag is up, adn whether it has been TIMING_MARGIN isnce
    void accEvaluateValues(long long time); 
    int getScore(){ return player_tracked.getScore();} // gets the current score
    

    private:
    bool hasAccelHit = false; // flag, held as true if there was recently an accelerometer hit
    eventTag AccelerometerTag = {ACCELEROMETER,0}; // always holds the time of an accelerometer, and is checked by evaluate values
    eventTag latestEvent; // the value and time of the most recent non-accelerometer event
    std::queue<eventTag> eventQueue; // tracks the order events were added
    Player player_tracked;
    long long timeOfLastAddedScore = 0;
    // called internally whenever an RFID is added
    // this function checks what events have been added in the queue, and adds points to the team accordingly
    void rfidEvaluateValues(long long time);
    void emptyQueue(); // pops values until empty.
};
#endif