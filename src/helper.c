#include "helper.h"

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
GUID parseGUID(char *str) {
    GUID guid;
    HRESULT hr = UuidFromString((RPC_CSTR) str, &guid);
    if (hr == RPC_S_INVALID_STRING_UUID) {
        fprintf(stderr, "Failed to parse GUID %s\n", str);
        exit(1);
    }
    return guid;
}