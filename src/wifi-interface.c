#include "wifi-interface.h"

/**
 * @brief Registers the clientHandle for the session with the native Wi-Fi API.
 *
 * (Singleton-Function)
 *
 * @return HANDLE - Singleton
 */
static HANDLE* getClientHandle() {
    static HANDLE client = NULL;
    if (client == NULL) {
        DWORD negotiatedVersion = 0;
        DWORD result = WlanOpenHandle(WLAN_API_MAKE_VERSION(2, 0), NULL, &negotiatedVersion, &client);

        if(result != ERROR_SUCCESS){
            fprintf(stderr, "WlanOpenHandle failed (error %lu). \n", result);
            exit(1);
        }
    }
    return client;
}

/**
 * @brief Lists enabled Wi-Fi interfaces with a number and description.
 *
 * Prints the interfaces to stdout and reports Windows API errors to stderr.
 */
void enumerateInterface() {
    HANDLE client = getClientHandle();

    WLAN_INTERFACE_INFO_LIST *interfaces = NULL;
    DWORD result = WlanEnumInterfaces(client, NULL, &interfaces);
    if(result != ERROR_SUCCESS) {
        fprintf(stderr, "WlanEnumInterfaces failed (error %lu). \n", result);
        exit(1);
    }

    if(interfaces->dwNumberOfItems == 0){
        puts("No enabled Wi-Fi interfaces found.");
    }else{
        puts("Wi-Fi interfaces:");
        for(DWORD i = 0; i < interfaces->dwNumberOfItems; ++i){
            printf(" %lu. %ls\n", i + 1, interfaces->InterfaceInfo[i].strInterfaceDescription);
        }
    }
    //The Native Wi-Fi API allocates the interface list.
    WlanFreeMemory(interfaces);
}

/**
 * @brief Performs cleanup of registered Handlers, etc.
 *
 * This function has to be called in main() with atexit().
 */
void cleanup(void) {
    HANDLE client = getClientHandle();
    WlanCloseHandle(client, NULL);
}
