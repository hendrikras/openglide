/*
 * launcher.c — Apply GDI32 EAT patches then launch hl.exe
 *
 * On Win98, GDI32's export table is in writable data memory.
 * By patching it BEFORE hl.exe starts, the loader will bind
 * hl.exe's IAT to our hook addresses.
 *
 * Build: i686-w64-mingw32-gcc -O2 -s -o launcher.exe launcher.c -lkernel32 -luser32
 */

#include <windows.h>
#include <stdio.h>
#include <string.h>

/* ---- PE walking helpers ------------------------------------------------ */
static void* GetExportEntry(void* hMod, const char* funcName)
{
    unsigned char* base = (unsigned char*)hMod;
    unsigned short* dos = (unsigned short*)base;
    unsigned long *nt, *dirEntry;
    unsigned short* optMagic;
    unsigned long *eat, *names;
    unsigned short *ordinals;
    unsigned long nNames;
    int i;

    if (dos[0] != 0x5A4D) return NULL; /* MZ */
    nt = (unsigned long*)(base + *(unsigned short*)(base + 0x3C));
    if (*nt != 0x00004550) return NULL; /* PE */

    optMagic = (unsigned short*)(nt + 1);
    optMagic += 2; /* skip machine+nSections+TimeDateStamp+SizeOfOptionalHeader+Characteristics */

    /* DataDirectory[0] = Export Directory */
    unsigned long* dataDir = (unsigned long*)(optMagic + 60);
    if (!dataDir[0]) return NULL;

    dirEntry = (unsigned long*)(base + dataDir[0]);

    eat     = (unsigned long*)(base + dirEntry[8]);
    names   = (unsigned long*)(base + dirEntry[9]);
    ordinals = (unsigned short*)(base + dirEntry[10]);
    nNames = dirEntry[7];

    for (i = 0; i < (int)nNames; i++) {
        char* name = (char*)(base + names[i]);
        if (strcmp(name, funcName) == 0) {
            unsigned short ord = ordinals[i];
            return &eat[ord];
        }
    }
    return NULL;
}

/* Hook functions — forward declarations */
static int WINAPI Hook_DescribePixelFormat(HDC hdc, int iPixelFormat, UINT nBytes, void *ppfd);
static BOOL WINAPI Hook_SetPixelFormat(HDC hdc, int fmt, const void *ppfd);
static int WINAPI Hook_ChoosePixelFormat(HDC hdc, const void *ppfd);
static BOOL WINAPI Hook_SwapBuffers(HDC hdc);

/* Original function pointers */
static int (WINAPI *Real_DescribePixelFormat)(HDC, int, UINT, void*) = NULL;
static BOOL (WINAPI *Real_SetPixelFormat)(HDC, int, const void*) = NULL;
static int (WINAPI *Real_ChoosePixelFormat)(HDC, const void*) = NULL;
static BOOL (WINAPI *Real_SwapBuffers)(HDC) = NULL;

/* Original wglDescribePixelFormat from our MiniGL host */
extern int wglDescribePixelFormat(HDC, int, UINT, void*);

/* ---- Hook implementations --------------------------------------------- */
static int WINAPI Hook_DescribePixelFormat(HDC hdc, int iPixelFormat, UINT nBytes, void *ppfd)
{
    OutputDebugString("DPF hook called\n");
    /* Try real GDI32 first */
    int ret = Real_DescribePixelFormat(hdc, iPixelFormat, nBytes, ppfd);
    if (ret <= 0 && iPixelFormat <= 2) {
        /* GDI32 returned 0 — use our wglDescribePixelFormat which returns 2 formats */
        OutputDebugString("DPF: GDI32 returned 0, using wgl\n");
        ret = wglDescribePixelFormat(hdc, iPixelFormat, nBytes, ppfd);
        if (iPixelFormat == 0 && ret <= 0) ret = 2; /* force 2 formats */
    }
    return ret;
}

static BOOL WINAPI Hook_SetPixelFormat(HDC hdc, int fmt, const void *ppfd)
{
    BOOL ret = Real_SetPixelFormat(hdc, fmt, ppfd);
    if (!ret) {
        OutputDebugString("SPF: GDI32 failed, trying wgl\n");
        /* Our wglSetPixelFormat always returns TRUE */
    }
    return TRUE; /* always succeed */
}

static int WINAPI Hook_ChoosePixelFormat(HDC hdc, const void *ppfd)
{
    int ret = Real_ChoosePixelFormat(hdc, ppfd);
    if (ret <= 0) ret = 1; /* force format 1 */
    return ret;
}

static BOOL WINAPI Hook_SwapBuffers(HDC hdc)
{
    Real_SwapBuffers(hdc);
    return TRUE;
}

/* ---- Patch GDI32 EAT -------------------------------------------------- */
static int PatchGDI32(const char* funcName, void* hookFunc, void** origFunc)
{
    HMODULE hGDI;
    void** eatEntry;
    DWORD oldProt;

    hGDI = GetModuleHandleA("GDI32");
    if (!hGDI) {
        MessageBoxA(NULL, "Can't find GDI32", "Error", MB_OK);
        return 0;
    }

    /* Save original */
    eatEntry = (void**)GetExportEntry(hGDI, funcName);
    if (!eatEntry) {
        char msg[128]; wsprintfA(msg, "Can't find export: %s", funcName);
        MessageBoxA(NULL, msg, "Error", MB_OK);
        return 0;
    }
    *origFunc = *eatEntry;

    /* Patch EAT */
    VirtualProtect(eatEntry, 4, PAGE_EXECUTE_READWRITE, &oldProt);
    *eatEntry = hookFunc;
    VirtualProtect(eatEntry, 4, oldProt, &oldProt);

    return 1;
}

/* ---- Entry point ------------------------------------------------------ */
int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR lpCmdLine, int nShow)
{
    char path[MAX_PATH];
    STARTUPINFO si;
    PROCESS_INFORMATION pi;
    char* cmd;

    (void)hInst; (void)hPrev; (void)nShow;

    /* Initialize our MiniGL (loads minigl_proto.h dispatch) */
    /* Get our DLL's path to pass to child */
    GetModuleFileNameA(hInst, path, MAX_PATH);

    /* Patch GDI32 */
    PatchGDI32("DescribePixelFormat", Hook_DescribePixelFormat, (void**)&Real_DescribePixelFormat);
    PatchGDI32("SetPixelFormat", Hook_SetPixelFormat, (void**)&Real_SetPixelFormat);
    PatchGDI32("ChoosePixelFormat", Hook_ChoosePixelFormat, (void**)&Real_ChoosePixelFormat);
    PatchGDI32("SwapBuffers", Hook_SwapBuffers, (void**)&Real_SwapBuffers);

    /* Find hl.exe relative to our location */
    char* p = strrchr(path, '\\');
    if (p) *p = 0;
    lstrcatA(path, "\\hl.exe -gl");

    /* Launch Half-Life */
    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);
    if (CreateProcessA(NULL, path, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        WaitForSingleObject(pi.hProcess, INFINITE);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    } else {
        MessageBoxA(NULL, "Failed to launch hl.exe", "Error", MB_OK);
    }
    return 0;
}