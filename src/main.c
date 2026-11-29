#include <stdint.h>
#include <orbis/UserService.h>

/*
 * This is the PS4 system browser API. OpenOrbis currently declares this
 * export without its arguments, so keep the verified PS4 SDK signature here.
 */
extern int32_t sceSystemServiceLaunchWebBrowser(const char *uri, void *param);

#define SELECTOR_URL "https://cdn.jsdelivr.net/gh/shayanplays21/GoldHEN-Quick-Launch@b2926356b0a61211c681454c8dfb4db6047e106e/assets/selector.html"
#define USER_SERVICE_ALREADY_INITIALIZED ((uint32_t)0x80960003u)

int main(void) {
    /*
     * The PS4 browser sample initializes UserService before requesting the
     * browser. The libraries are linked normally so the app CRT loads them.
     */
    int32_t user_result = sceUserServiceInitialize(NULL);
    if (user_result != 0 &&
        (uint32_t)user_result != USER_SERVICE_ALREADY_INITIALIZED) {
        return user_result;
    }

    int32_t browser_result = sceSystemServiceLaunchWebBrowser(SELECTOR_URL, NULL);

    /*
     * Do not terminate a UserService instance that was already initialized
     * by the system or another component.
     */
    if (user_result == 0) {
        int32_t terminate_result = sceUserServiceTerminate();
        if (browser_result == 0 && terminate_result != 0) {
            return terminate_result;
        }
    }

    return browser_result;
}
