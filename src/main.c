#include <stddef.h>
#include <stdint.h>
#include <orbis/libkernel.h>

#include "selector.h"

#define SYSTEM_SERVICE_PATH "/system/common/lib/libSceSystemService.sprx"

typedef int32_t (*BrowserLaunchFunction)(const char *uri, void *param);

int main(void) {
    /*
     * Resolve the browser API from the loaded SystemService module.
     * Do not link libSceSystemService as a normal import: the module is
     * loaded at runtime and its export is obtained with sceKernelDlsym.
     */
    int32_t module_handle = (int32_t)sceKernelLoadStartModule(
        SYSTEM_SERVICE_PATH, 0, NULL, 0, NULL, NULL
    );
    if (module_handle < 0) {
        return module_handle;
    }

    BrowserLaunchFunction launch_browser = NULL;
    int32_t result = sceKernelDlsym(
        module_handle,
        "sceSystemServiceLaunchWebBrowser",
        (void **)&launch_browser
    );
    if (result < 0) {
        return result;
    }
    if (launch_browser == NULL) {
        return -1;
    }

    return launch_browser(SELECTOR_URL, NULL);
}
