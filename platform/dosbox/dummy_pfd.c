int WINAPI wglChoosePixelFormat(HDC hdc, const void *ppfd) {
    (void)hdc; (void)ppfd;
    return 1;
}
BOOL WINAPI wglSetPixelFormat(HDC hdc, int format, const void *ppfd) {
    (void)hdc; (void)format; (void)ppfd;
    return TRUE;
}
int WINAPI wglDescribePixelFormat(HDC hdc, int iPixelFormat, UINT nBytes, void *ppfd) {
    (void)hdc; (void)iPixelFormat; (void)nBytes;
    if (ppfd && nBytes >= 40) {
        /* fill with dummy valid data */
        DWORD *p = (DWORD*)ppfd;
        p[0] = 40; /* nSize */
        p[1] = 1;  /* nVersion */
        p[2] = 0x24; /* dwFlags: PFD_DRAW_TO_WINDOW (4) | PFD_SUPPORT_OPENGL (0x20) */
        p[3] = 0;  /* iPixelType: PFD_TYPE_RGBA */
        p[4] = 32; /* cColorBits */
        /* zero the rest */
    }
    return 1; /* max pixel format index */
}
int WINAPI ChoosePixelFormat(HDC hdc, const void *ppfd) { return wglChoosePixelFormat(hdc, ppfd); }
BOOL WINAPI SetPixelFormat(HDC hdc, int format, const void *ppfd) { return wglSetPixelFormat(hdc, format, ppfd); }
int WINAPI DescribePixelFormat(HDC hdc, int iPixelFormat, UINT nBytes, void *ppfd) { return wglDescribePixelFormat(hdc, iPixelFormat, nBytes, ppfd); }
BOOL WINAPI SwapBuffers(HDC hdc) {
    extern BOOL WINAPI wglSwapBuffers(HDC hdc);
    return wglSwapBuffers(hdc);
}
