#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int32_t sceUserServiceInitialize(void *param);
int32_t sceUserServiceTerminate(void);
int32_t sceSystemServiceLaunchWebBrowser(const char *uri, void *param);

#define LAUNCHER_URL "https://shayanplays21.github.io/GoldHEN-Quick-Launch/"

int main(void) {
    int32_t result = sceUserServiceInitialize(NULL);
    if (result != 0) {
        fprintf(stderr, "UserService initialization failed: 0x%08X\n", (unsigned int)result);
        return EXIT_FAILURE;
    }

    result = sceSystemServiceLaunchWebBrowser(LAUNCHER_URL, NULL);
    sceUserServiceTerminate();

    if (result != 0) {
        fprintf(stderr, "Browser launch failed: 0x%08X\n", (unsigned int)result);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
