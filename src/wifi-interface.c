#include "wifi-interface.h"

/**
 * @brief Registers the clientHandle for the session with the native Wi-Fi API.
 *
 * (Singleton-Function)
 *
 * @return HANDLE - Singleton
 */
static HANDLE getClientHandle(void) {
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
 * @return WLAN_INTERFACE_INFO_LIST* - Pointer to interfaces
 */
WLAN_INTERFACE_INFO_LIST* enumerateInterface() {
    HANDLE client = getClientHandle();

    WLAN_INTERFACE_INFO_LIST *interfaces = NULL;
    DWORD result = WlanEnumInterfaces(client, NULL, &interfaces);
    if(result != ERROR_SUCCESS) {
        fprintf(stderr, "WlanEnumInterfaces failed (error %lu). \n", result);
        exit(1);
    }
    return interfaces;
}

WLAN_BSS_LIST* scanNetworks(GUID interfaceGUID) {
    HANDLE client = getClientHandle();

    WLAN_BSS_LIST *networks = null;

    DWORD result = WlanScan(client, &interfaceGUID, NULL, NULL, NULL);

    if(result != ERROR_SUCCESS) {
        fprintf(stderr, "WlanScan failed (error %lu).\n", result);
        exit(1);
    }
    
    //wait for scan to finish
    Sleep(4000);

    result = WlanGetNetworkBssList(
        client,
        &interfaceGUID,
        NULL,
        dot11_BSS_type_any,
        FALSE,
        NULL,
        &networks
    );

    if(result != ERROR_SUCCESS){
        fprint(stderr, "WlanGetNetworkBssList failed (error %lu).\n", result)
        exit(1);
    }

    return networks;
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
