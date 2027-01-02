#include "helper.h"

static int hexValue(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

/**
 * @brief Prints GUID to the cli
 *
 * @param guid to print
 */
void printGUID(GUID guid) {
    printf("GUID: %08lX-%04hX-%04hX-%02hhX%02hhX-%02hhX%02hhX%02hhX%02hhX%02hhX%02hhX\n",
        guid.Data1, guid.Data2, guid.Data3,
        guid.Data4[0], guid.Data4[1], guid.Data4[2], guid.Data4[3],
        guid.Data4[4], guid.Data4[5], guid.Data4[6], guid.Data4[7]);
}

/**
 * @brief Parses a string to a GUID. Exits program on fail.
 *
 * @param str to parse
 * @return GUID - parsed GUID
 */
bool parseGUID(const char *str, GUID *guid) {
    HRESULT hr = UuidFromString((RPC_CSTR) str, guid);
    if (hr == RPC_S_INVALID_STRING_UUID) {
        return false;
    }
    return true;
}

bool parseBSSID(const char *str, DOT11_MAC_ADDRESS *mac) {
    DOT11_MAC_ADDRESS result;

    if (str == NULL || strlen(str) != 17)
        return false;

    for (int i = 0; i < 6; i++) {
        const char *p = str + i * 3;
        int high = hexValue(p[0]);
        int low  = hexValue(p[1]);

        if (high < 0 || low < 0 || (i < 5 && p[2] != ':'))
            return false;

        result[i] = (UCHAR)((high << 4) | low);
    }

    memcpy(mac, result, sizeof(result));
    return true;
}

bool isSameSSID(const DOT11_SSID *ssid1, const DOT11_SSID *ssid2) {
    return !memcmp(ssid1, ssid2, ssid1->uSSIDLength);
}

bool isDuplicateNetwork(const WLAN_AVAILABLE_NETWORK_LIST *list, DWORD index) {
    const WLAN_AVAILABLE_NETWORK *item = &list->Network[index];
    if (item->dwFlags & WLAN_AVAILABLE_NETWORK_HAS_PROFILE) return false;

    for (DWORD i = 0; i < list->dwNumberOfItems; i++) {
        if (isSameSSID(&list->Network[i].dot11Ssid, &item->dot11Ssid) &&
            (list->Network[i].dwFlags & WLAN_AVAILABLE_NETWORK_HAS_PROFILE)) {
            return true;
        };
    }
    return false;
}