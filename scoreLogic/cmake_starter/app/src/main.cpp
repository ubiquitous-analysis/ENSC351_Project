#include "scoreLogic.h"
#include "hal/timingFunctions.h"
#include "eventEnums.h"
#include "udpListener.h"
#include "stdio.h"
int main(){
    printf("Hello, is this working?\n");
    scoreLogic_init();
    printf("finished initializing\n");
    udpListener_init();
    printf("STARTING PROGRAM!!!");
    for (int i= 0;i<200000; i++){
        sleepForMs(1000);
        printf("the p1 score is %d\n",scoreLogic_getScore(PLAYER_1));
        printf("the p2 score is %d\n",scoreLogic_getScore(PLAYER_2));

    }
    //udpListener_cleanup();
    scoreLogic_cleanup();
}