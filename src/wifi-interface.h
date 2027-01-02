#ifndef WIFI_INTERFACE_H
#define WIFI_INTERFACE_H

#include <stdio.h>
#include <windows.h>
#include <wlanapi.h>

struct ScanResult {
    WLAN_BSS_LIST *bss_list;
    WLAN_AVAILABLE_NETWORK_LIST *network_list;
};

WLAN_INTERFACE_INFO_LIST* enumerateInterface();
WLAN_CONNECTION_ATTRIBUTES* getConnectionInfo(GUID interfaceGUID);
struct ScanResult scanNetworks(GUID *interfaceGUID);
void connectToAccessPoint(GUID *interfaceGUID, PWLAN_CONNECTION_PARAMETERS pConnectionParameters);
void registerListener(DWORD notifSource, WLAN_NOTIFICATION_CALLBACK notifCallback);
void disconnectNetwork(GUID interfaceGUID);
void printError(const char *what, DWORD code);
void cleanup(void);

#endif //WIFI_INTERFACE_H
