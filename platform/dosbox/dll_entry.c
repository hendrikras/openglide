/*
 * Minimal DLL entry point for GLIDE2X.DLL.
 * Avoids pulling in the full CRT startup (and its UCRT dependencies).
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

static void w32log_entry(const char *msg) {
    HANDLE h = CreateFileA("C:\\glide2x.log",
                           GENERIC_WRITE, FILE_SHARE_READ,
                           NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h != INVALID_HANDLE_VALUE) {
        DWORD written;
        SetFilePointer(h, 0, NULL, FILE_END);
        WriteFile(h, msg, lstrlenA(msg), &written, NULL);
        CloseHandle(h);
    }
}

static LONG WINAPI MyUEF(EXCEPTION_POINTERS *ep)
{
    char buf[128];
    wsprintfA(buf, "dll: EXCEPTION code=0x%08x addr=0x%08x\r\n",
              (unsigned)ep->ExceptionRecord->ExceptionCode,
              (unsigned)(size_t)ep->ExceptionRecord->ExceptionAddress);
    w32log_entry(buf);
    return EXCEPTION_CONTINUE_SEARCH;
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved)
{
    (void)hinstDLL; (void)lpvReserved;
    if (fdwReason == DLL_PROCESS_ATTACH) {
        w32log_entry("dll: DllMain ATTACH\r\n");
        SetUnhandledExceptionFilter(MyUEF);
    } else if (fdwReason == DLL_PROCESS_DETACH) {
        w32log_entry("dll: DllMain DETACH\r\n");
    }
    return TRUE;
}
