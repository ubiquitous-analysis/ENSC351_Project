#ifndef _UDP_LISTENER_H
#define _UDP_LISTENER_H

#include <stdbool.h>

void udpListener_init(void);
void udpListener_cleanup(void);

bool udpListener_stop(void);

#endif