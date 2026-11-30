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
    sleepForMs(10000);
    //udpListener_cleanup();
    scoreLogic_cleanup();
}