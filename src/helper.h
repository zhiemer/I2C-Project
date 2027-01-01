#ifndef WIFI_MANAGER_HELPER_H
#define WIFI_MANAGER_HELPER_H
#include <windows.h>
#include <rpc.h>
#include <stdbool.h>
#include <stdio.h>

void printGUID(GUID guid);
bool parseGUID(const char *str, GUID *guid);

#endif //WIFI_MANAGER_HELPER_H
