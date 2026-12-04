#include "scoreLogic.h"
#include "hal/timingFunctions.h"
#include "eventEnums.h"
#include "udpListener.h"
#include "udp_scoreboard.h"
#include "stdio.h"
int main(){
    scoreLogic_init();
    printf("scoreLLogic_init complete\n");
    udpListener_init();
    printf("udpListener_init complete\n");
    scoreboard_init();
    printf("scoreboard_init complete\n");

    for (int i= 0;i<200000; i++){
        sleepForMs(100);
        printf("the p1 score is %d\n",scoreLogic_getScore(PLAYER_1));
        printf("the p2 score is %d\n",scoreLogic_getScore(PLAYER_2));
        scoreboard_send(scoreLogic_getScore(PLAYER_2), scoreLogic_getScore(PLAYER_1));

    }

    scoreboard_cleanup();
    udpListener_cleanup();
    scoreLogic_cleanup();
}