#include <stddef.h>
#include <stdint.h>
#include <orbis/libkernel.h>

/*
 * The SystemService module must be loaded before calling its browser API.
 * Linking the import alone does not guarantee that the SPRX is loaded.
 */
extern int32_t sceSystemServiceLaunchWebBrowser(const char *uri, void *param);

#include "selector.h"

#define SYSTEM_SERVICE_PATH "/system/common/lib/libSceSystemService.sprx"

int main(void) {
    int32_t module_handle = (int32_t)sceKernelLoadStartModule(
        SYSTEM_SERVICE_PATH, 0, NULL, 0, NULL, NULL
    );

    if (module_handle < 0) {
        return module_handle;
    }

    return sceSystemServiceLaunchWebBrowser(SELECTOR_URL, NULL);
}
