#ifndef WIFI_INTERFACE_H
#define WIFI_INTERFACE_H

#include <stdio.h>
#include <windows.h>
#include <wlanapi.h>

WLAN_INTERFACE_INFO_LIST* enumerateInterface();
WLAN_BSS_LIST* scanNetworks(GUID *interfaceGUID);
void printError(const char *what, DWORD code);
void cleanup(void);

#endif //WIFI_INTERFACE_H
