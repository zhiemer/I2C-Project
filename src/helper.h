#ifndef WIFI_MANAGER_HELPER_H
#define WIFI_MANAGER_HELPER_H
#include <windows.h>
#include <rpc.h>
#include <stdio.h>

void printGUID(GUID guid);
GUID parseGUID(char *str);

#endif //WIFI_MANAGER_HELPER_H
