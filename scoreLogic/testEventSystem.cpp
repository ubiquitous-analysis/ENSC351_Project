#include "eventSystem.h"
#include "stdio.h"
#include "eventEnums.h"
#include "timingFunctions.h"
#include "cassert"

int main(){
    // start by testing the score adding functions.
    EventSystem s1;
    // /******************************************************************/
    // // Test buttons that add score:
    // /******************************************************************/
    // s1.addEvent(INCR_BUTTON,getTimeInMs());
    // printf("score: %d\n",s1.getScore());
    // s1.addEvent(DECR_BUTTON,getTimeInMs());
    // printf("score: %d\n",s1.getScore());
    // s1.addEvent(UNDO_BUTTON,getTimeInMs());
    // printf("score: %d\n",s1.getScore());
    // s1.addEvent(setWIN_BUTTON,getTimeInMs());
    // printf("score: %d\n",s1.getScore());
    // /******************************************************************/

    // Test cases for tonight:
    // 1) When I add an accelerometer and test it 1 s later, does it add a point?
    // 2) when I add an accelerometer and test it < 500 s later, does it add a point?
    
    // 3) when I add breakbeam, then RFID, does it add 21 points
    // 4) when I add ultrasonic, then RFID does it add 3 points?
    // 5) when I add ultrasonic, then breakbeam, then RFID, does it add 3 points?
    // 6abc) when I add an accelerometer, then wait >500, then ultrasonid/rfid/breakbeam, does it add 1 point?
    // 7abc) when I add an accelerometer, then wait <500, then ultrasonid/rfid/breakbeam, does it add no points?
    // all tests Passed!!!!
/************************************************************** */
    // TEST 1
    s1.addEvent(ACCELEROMETER,getTimeInMs());
    sleepForMs(1000);
    s1.accEvaluateValues(getTimeInMs());
    assert(s1.getScore()==1);
    printf("----------------TEST 1 PASSED------------------\n");
/************************************************************** */
s1.addEvent(UNDO_BUTTON,getTimeInMs()); // reset score to 0
/************************************************************** */
    // TEST 2
    s1.addEvent(ACCELEROMETER,getTimeInMs());
    sleepForMs(300);
    s1.accEvaluateValues(getTimeInMs());
    assert(s1.getScore()==0);
    printf("----------------TEST 2 PASSED------------------\n");
/************************************************************** */
/************************************************************** */
    // TEST 3
    s1.addEvent(BREAKBEAM,getTimeInMs());
    sleepForMs(10);
    s1.addEvent(RFID,getTimeInMs());
    sleepForMs(10);
    assert(s1.getScore()==21);
    printf("----------------TEST 3 PASSED------------------\n");
/************************************************************** */
s1.addEvent(UNDO_BUTTON,getTimeInMs());
/************************************************************** */
    // TEST 4
    s1.addEvent(ULTRASONIC,getTimeInMs());
    sleepForMs(10);
    s1.addEvent(RFID,getTimeInMs());
    sleepForMs(10);
    assert(s1.getScore()==3);
    printf("----------------TEST 4 PASSED------------------\n");
/************************************************************** */
s1.addEvent(UNDO_BUTTON,0);
/************************************************************** */
    // TEST 4
    s1.addEvent(ULTRASONIC,getTimeInMs());
    sleepForMs(10);
    s1.addEvent(BREAKBEAM,getTimeInMs());
    sleepForMs(10);
    s1.addEvent(RFID,getTimeInMs());
    sleepForMs(10);
    assert(s1.getScore()==3);
    printf("----------------TEST 5 PASSED------------------\n");
/************************************************************** */
s1.addEvent(UNDO_BUTTON,0);
/************************************************************** */
    // TEST 4
    s1.addEvent(ULTRASONIC,getTimeInMs());
    sleepForMs(10);
    s1.addEvent(BREAKBEAM,getTimeInMs());
    sleepForMs(10);
    s1.addEvent(RFID,getTimeInMs());
    sleepForMs(10);
    assert(s1.getScore()==3);
    printf("----------------TEST 5 PASSED------------------\n");
/************************************************************** */
s1.addEvent(UNDO_BUTTON,0);
/************************************************************** */
    // TEST 4
    assert(s1.getScore()==0);
    sleepForMs(1000);
    s1.addEvent(ACCELEROMETER,getTimeInMs());

    sleepForMs(1000);
    s1.addEvent(ULTRASONIC,getTimeInMs());
    assert(s1.getScore()==1);
    s1.addEvent(RFID,getTimeInMs());

    printf("----------------TEST 6 PASSED------------------\n");
/************************************************************** */
s1.addEvent(UNDO_BUTTON,0);
s1.addEvent(UNDO_BUTTON,0);
/************************************************************** */
    // TEST 7
    assert(s1.getScore() ==0);
    sleepForMs(1000);
    s1.addEvent(ACCELEROMETER,getTimeInMs());
    sleepForMs(300);
    s1.addEvent(ULTRASONIC,getTimeInMs());
    s1.addEvent(RFID,getTimeInMs());
    assert(s1.getScore()==3);
    printf("----------------TEST 7 PASSED------------------\n");
/************************************************************** */
}