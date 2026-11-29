#include <stdio.h>
#include <stdlib.h>

typedef int32_t int32_t;
int sceUserServiceInitialize(void *param);
int sceUserServiceTerminate(void);
int sceSystemServiceLaunchWebBrowser(const char *uri, void *param);

#define LAUNCHER_URL "https://shayanplays21.github.io/GoldHEN-Quick-Launch/"

int main(void) {
    int result = sceUserServiceInitialize(NULL);
    if (result != 0) {
        fprintf(stderr, "UserService initialization failed: 0x%08X\n", result);
        return EXIT_FAILURE;
    }

    result = sceSystemServiceLaunchWebBrowser(LAUNCHER_URL, NULL);
    sceUserServiceTerminate();

    if (result != 0) {
        fprintf(stderr, "Browser launch failed: 0x%08X\n", result);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
