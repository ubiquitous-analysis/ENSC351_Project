#include "scoreLogic.h"
#include "hal/timingFunctions.h"
#include "eventEnums.h"
#include "udpListener.h"
#include "stdio.h"
int main(){
    scoreLogic_init();
    udpListener_init();
    printf("STARTING PROGRAM!!!");
    sleepForMs(10000);
    udpListener_cleanup();
    scoreLogic_cleanup();
}