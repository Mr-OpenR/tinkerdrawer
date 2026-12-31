// The two things the window needs from Windows that Blood's libraries do not offer yet.
#include <windows.h>
#include <stdint.h>
#include <string.h>

// Copies text and asks Windows to keep it out of the clipboard history (Win+V) and off other devices.
uint32_t tinker_copy_secret(const uint8_t *text, size_t len) {
    if (len > 1u << 20) return 0;
    int wide = len ? MultiByteToWideChar(CP_UTF8, 0, (const char *)text, (int)len, NULL, 0) : 0;
    if (len && wide <= 0) return 0;
    HGLOBAL words = GlobalAlloc(GMEM_MOVEABLE, ((size_t)wide + 1) * sizeof(WCHAR));
    WCHAR *at = words ? GlobalLock(words) : NULL;
    if (!at) { if (words) GlobalFree(words); return 0; }
    if (len) MultiByteToWideChar(CP_UTF8, 0, (const char *)text, (int)len, at, wide);
    at[wide] = 0;
    GlobalUnlock(words);

    if (!OpenClipboard(NULL)) { GlobalFree(words); return 0; }
    uint32_t ok = 0;
    // Marked before the text goes in, so that it is never there unmarked.
    HGLOBAL mark = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, sizeof(DWORD));
    if (EmptyClipboard() && mark) {
        UINT hidden = RegisterClipboardFormatW(L"ExcludeClipboardContentFromMonitorProcessing");
        if (hidden && SetClipboardData(hidden, mark)) {
            mark = NULL;
            if (SetClipboardData(CF_UNICODETEXT, words)) { words = NULL; ok = 1; }
        }
    }
    CloseClipboard();
    if (mark) GlobalFree(mark);
    if (words) GlobalFree(words);
    return ok;
}

// Blood's window library draws on the low-power graphics chip. When the screen hangs on another
// card, the picture tears and stays torn, so the window is drawn by the processor instead. Setting
// BLOOD_UI_FORCE_WARP=0 before starting keeps the graphics chip.
// shortcut: no graphics chip on Windows, go back when Blood picks the card the screen is on.
void tinker_steady_drawing(void) {
    char seen[2];
    if (GetEnvironmentVariableA("BLOOD_UI_FORCE_WARP", seen, sizeof seen) == 0) SetEnvironmentVariableA("BLOOD_UI_FORCE_WARP", "1");
}
