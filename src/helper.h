#ifndef WIFI_MANAGER_HELPER_H
#define WIFI_MANAGER_HELPER_H

#include <windows.h>
#include <rpc.h>
#include <stdbool.h>
#include <stdio.h>
#include <windot11.h>
#include <wlanapi.h>

void printGUID(GUID guid);
bool parseGUID(const char *str, GUID *guid);
bool parseBSSID(const char *str, DOT11_MAC_ADDRESS *mac);
bool isSameSSID(const DOT11_SSID *ssid1, const DOT11_SSID *ssid2);
bool isDuplicateNetwork(const WLAN_AVAILABLE_NETWORK_LIST *list, DWORD index);

#endif //WIFI_MANAGER_HELPER_H
