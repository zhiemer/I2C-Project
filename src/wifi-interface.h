#ifndef WIFI_INTERFACE_H
#define WIFI_INTERFACE_H

#include <stdio.h>
#include <windows.h>
#include <wlanapi.h>

void enumerateInterface();
void cleanup(void);

#endif //WIFI_INTERFACE_H
