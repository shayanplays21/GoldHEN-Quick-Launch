#include <stdint.h>
#include <orbis/UserService.h>

/*
 * The PS4 browser API is imported from libSceSystemService. OpenOrbis
 * currently declares this export without arguments, so use the verified
 * PS4 SDK signature in this translation unit.
 */
extern int32_t sceSystemServiceLaunchWebBrowser(const char *uri, void *param);

#define SELECTOR_URL "https://html-preview.github.io/?url=https%3A%2F%2Fgithub.com%2Fshayanplays21%2FGoldHEN-Quick-Launch%2Fblob%2Fb2926356b0a61211c681454c8dfb4db6047e106e%2Fassets%2Fselector.html"
#define USER_SERVICE_ALREADY_INITIALIZED ((uint32_t)0x80960003u)

int main(void) {
    /*
     * The PS4 SDK browser sample initializes UserService before requesting
     * the browser. Both system libraries are linked normally so the app CRT
     * loads their imports at startup.
     */
    int32_t user_result = sceUserServiceInitialize(NULL);
    if (user_result != 0 &&
        (uint32_t)user_result != USER_SERVICE_ALREADY_INITIALIZED) {
        return user_result;
    }

    int32_t browser_result = sceSystemServiceLaunchWebBrowser(SELECTOR_URL, NULL);

    /* Do not terminate a UserService instance that was already initialized. */
    if (user_result == 0) {
        int32_t terminate_result = sceUserServiceTerminate();
        if (browser_result == 0 && terminate_result != 0) {
            return terminate_result;
        }
    }

    return browser_result;
}
