#ifndef WIFI_INTERFACE_H
#define WIFI_INTERFACE_H

#include <stdio.h>
#include <windows.h>
#include <wlanapi.h>

WLAN_INTERFACE_INFO_LIST* enumerateInterface();
void scanNetworks(GUID interfaceGUID);
void cleanup(void);

#endif //WIFI_INTERFACE_H
