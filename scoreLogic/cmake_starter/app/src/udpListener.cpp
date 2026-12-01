#include "udpListener.h"
#include "eventEnums.h"
#include "scoreLogic.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 12345
#define MAX_LEN 4096

static bool is_initialized = false;
static bool s_stop = false;
static pthread_t s_thread; // creating background thread
static int socketDescriptor = -1;

static void* udpListenerThreadProcess(void* arg) {
    (void) arg;
    
    while(is_initialized) {
        // remote client address struct
        struct sockaddr_in sinRemote; // UDP server programming 2/3 - read
        unsigned int sin_len = sizeof(sinRemote);
        char messageRx[MAX_LEN];

        // receiving incoming packet
        int bytesRx = recvfrom(socketDescriptor, messageRx, MAX_LEN - 1, 0, 
            (struct sockaddr*) &sinRemote, &sin_len);
        if (bytesRx < 0) break; // in case recvfrom fails

        messageRx[bytesRx] = 0; // null-terminate
        messageRx[strcspn(messageRx, "\r\n")] = 0; // remove \n 
        // Replying

        // <enter> repeating the previous command:
        // static char prevCommand[MAX_LEN] = "blep"; 
        // if (strlen(messageRx) == 0) {
        //     // user sent blank input; reuse prev command
        //     strncpy(messageRx, prevCommand, sizeof(messageRx) - 1);
        //     messageRx[sizeof(messageRx) - 1] = '\0';
        // } else {
        //     // user sent new command, write into prevComamnd
        //     strncpy(prevCommand, messageRx, sizeof(prevCommand) - 1);
        //     prevCommand[sizeof(prevCommand) - 1] = '\0';
        // }

        //char messageTx[MAX_LEN];

        enum player player_num;
        if (strstr(messageRx, "P_ONE") != NULL) {
            player_num = PLAYER_1;
        } else if (strstr(messageRx, "P_TWO") != NULL) {
            player_num = PLAYER_2;
        }

        if (strncmp(messageRx, "RFID_TAG", 8) == 0) { // RFID
            scoreLogic_markEvent(RFID, player_num);
        }
        else if (strncmp(messageRx, "BREAKBEAM STATUS", 16) == 0) { // BREAKBEAM
            if (strncmp(messageRx + 17, "BROKEN", 6) == 0) {
                scoreLogic_markEvent(BREAKBEAM, player_num);
            }
        }
        else if (strncmp(messageRx, "HIT DETECTED", 12) == 0) { // ACCELEROMETER
            if (strstr(messageRx, "YES") != NULL) {
                scoreLogic_markEvent(ACCELEROMETER, player_num);
            }
        }
        else if (strncmp(messageRx, "ULTRASONIC", 10) == 0) { // ULTRASONIC
            if (strchr(messageRx, '1') != NULL) {
                scoreLogic_markEvent(ULTRASONIC, player_num);
            }
        }
        else if (strncmp(messageRx, "FOB KEY PRESSED", 15) == 0) { // FOB
            switch (messageRx[17]) {
                case '0': // sigA: INCR
                    scoreLogic_markEvent(INCR_BUTTON, player_num);
                    break;
                case '1': // sigB: DECR
                    scoreLogic_markEvent(DECR_BUTTON, player_num);
                    break;
                case '2': // sigC: UNDO
                    scoreLogic_markEvent(UNDO_BUTTON, player_num);
                    break;
                case '3': // sigD: SETWIN
                    scoreLogic_markEvent(setWIN_BUTTON, player_num);
                    break;
                default:
                    break;
            }
        }

        // send reply back to sender
        //sin_len = sizeof(sinRemote);
        //sendto(socketDescriptor, messageTx, strlen(messageTx), 0, 
        //        (struct sockaddr*) &sinRemote, sin_len);
    }
    return NULL; // once told to exit while loop
}


void udpListener_init(void) {
    printf("UDP -- INITIALIZING\n");
    assert(!is_initialized);
    s_stop = false; // in case we reinitialize and stop was true
    // create socket
    socketDescriptor = socket(PF_INET, SOCK_DGRAM, 0);
    // struct as found in lecs
    struct sockaddr_in sin;
    memset(&sin, 0, sizeof(sin));
    sin.sin_family = AF_INET;
    sin.sin_addr.s_addr = htonl(INADDR_ANY);
    sin.sin_port = htons(PORT);
    

    // bind socket
    if (bind(socketDescriptor, (struct sockaddr*) &sin, sizeof(sin)) < 0) { // in case of failure
        perror("UDP socket bind failure");
        close(socketDescriptor);
        socketDescriptor = -1;
        exit(EXIT_FAILURE);
    }
    
    // thread initialization
    is_initialized = true;
    pthread_create(&s_thread, NULL, udpListenerThreadProcess, NULL);
    printf("UDP -- GOT HERE!\n");
}

void udpListener_cleanup(void) {
    if(!is_initialized) return;
    is_initialized = false;

    // close socket before joining thread
    if (socketDescriptor >= 0) { // if socket has been initialized
        close(socketDescriptor); // close it
        socketDescriptor = -1;   // revert back to -1
    }
    pthread_join(s_thread, NULL); // waits for thread to finish current iteration
}

bool udpListener_stop(void) {
    return s_stop;
}


