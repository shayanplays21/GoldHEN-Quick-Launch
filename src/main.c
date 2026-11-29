#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int32_t sceUserServiceInitialize(void *param);
int32_t sceUserServiceTerminate(void);
int32_t sceSystemServiceLaunchWebBrowser(const char *uri, void *param);

/* Embedded selector: no hosted webpage is needed. */
static const char SELECTOR_URL[] =
    "data:text/html;base64,PCFkb2N0eXBlIGh0bWw+PG1ldGEgY2hhcnNldD11dGYtOD48bWV0YSBuYW1lPXZpZXdwb3J0"
    "IGNvbnRlbnQ9IndpZHRoPWRldmljZS13aWR0aCxpbml0aWFsLXNjYWxlPTEiPjx0aXRsZT5H"
    "b2xkSEVOIFF1aWNrIExhdW5jaDwvdGl0bGU+PHN0eWxlPmJvZHl7YmFja2dyb3VuZDojMTAx"
    "NTIyO2NvbG9yOiNmZmY7Zm9udDoyMHB4IEFyaWFsO21hcmdpbjoyOHB4fWgxe2NvbG9yOiM3"
    "OWI4ZmZ9YnV0dG9ue2Rpc3BsYXk6YmxvY2s7d2lkdGg6MTAwJTtwYWRkaW5nOjE3cHg7bWFy"
    "Z2luOjEycHggMDtiYWNrZ3JvdW5kOiMyNDM2NTA7Y29sb3I6d2hpdGU7Ym9yZGVyOjFweCBz"
    "b2xpZCAjNTI3OWE1O2JvcmRlci1yYWRpdXM6OXB4O2ZvbnQtc2l6ZToxOHB4fWJ1dHRvbjpm"
    "b2N1c3tvdXRsaW5lOjNweCBzb2xpZCAjNzliOGZmfXNtYWxse2NvbG9yOiNhYWI4Y2F9PC9z"
    "dHlsZT48aDE+R29sZEhFTiBRdWljayBMYXVuY2g8L2gxPjxwPlNlbGVjdCBhIFBTNCBob3N0"
    "OjwvcD48YnV0dG9uIG9uY2xpY2s9ImdvKCdodHRwczovL25hemt5LmdpdGh1Yi5pby9QU0Zy"
    "ZWUvJykiPk5hemt5IFBTRnJlZTwvYnV0dG9uPjxidXR0b24gb25jbGljaz0iZ28oJ2h0dHBz"
    "Oi8vd2Via2l0dHkuYXJhYnBpeGVsLm5ldC8nKSI+V2ViS2l0dHk8L2J1dHRvbj48YnV0dG9u"
    "IG9uY2xpY2s9ImdvKCdodHRwczovL3JhdzEzZy5naXRodWIuaW8vJykiPlJhdzEzRzwvYnV0"
    "dG9uPjxidXR0b24gb25jbGljaz0iZ28oJ2h0dHBzOi8vZ2FtZXJoYWNrLmdpdGh1Yi5pby9n"
    "MmFsbC8nKSI+R2FtZXJIYWNrIEcyQWxsPC9idXR0b24+PGJ1dHRvbiBvbmNsaWNrPSJnbygn"
    "aHR0cHM6Ly9rYXJvMjE4LmlyLycpIj5LYXJvMjE4PC9idXR0b24+PGJ1dHRvbiBvbmNsaWNr"
    "PSJnbygnaHR0cHM6Ly9wczRib290LmdpdGh1Yi5pby8nKSI+UFM0Qm9vdDwvYnV0dG9uPjxi"
    "dXR0b24gb25jbGljaz0iY3VzdG9tKCkiPkN1c3RvbSBVUkw8L2J1dHRvbj48c21hbGw+T25s"
    "eSBvcGVuIGhvc3RzIHlvdSB0cnVzdC4gQW4gaW50ZXJuZXQgY29ubmVjdGlvbiBpcyByZXF1"
    "aXJlZC48L3NtYWxsPjxzY3JpcHQ+ZnVuY3Rpb24gZ28odSl7bG9jYXRpb24uaHJlZj11fWZ1"
    "bmN0aW9uIGN1c3RvbSgpe3ZhciB1PXByb21wdCgnRW50ZXIgYSB3ZWJzaXRlIFVSTCAoaHR0"
    "cHM6Ly8gb3IgaHR0cDovLyk6Jyk7aWYoIXUpcmV0dXJuO3U9dS50cmltKCk7aWYoIS9eaHR0"
    "cHM/OlwvXC8vaS50ZXN0KHUpKXthbGVydCgnVVJMIG11c3Qgc3RhcnQgd2l0aCBodHRwOi8v"
    "IG9yIGh0dHBzOi8vJyk7cmV0dXJufWxvY2F0aW9uLmhyZWY9dX08L3NjcmlwdD4=";

int main(void) {
    int32_t result = sceUserServiceInitialize(NULL);
    if (result != 0) {
        fprintf(stderr, "UserService initialization failed: 0x%08X\n", (unsigned int)result);
        return EXIT_FAILURE;
    }
    result = sceSystemServiceLaunchWebBrowser(SELECTOR_URL, NULL);
    sceUserServiceTerminate();
    if (result != 0) {
        fprintf(stderr, "Browser launch failed: 0x%08X\n", (unsigned int)result);
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
