// The things the window needs from Windows that Blood's libraries do not offer yet.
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

// Copies a square picture as a PNG and as a plain bitmap. Blood's own copy has the PNG alone, which
// Paint and many older programs cannot paste. `rgba` is the same picture, top row first.
uint32_t tinker_copy_picture(const uint8_t *png, size_t png_len, const uint8_t *rgba, size_t rgba_len, uint64_t side) {
    if (!png_len || !side || side > 4096 || rgba_len != side * side * 4) return 0;
    HGLOBAL file = GlobalAlloc(GMEM_MOVEABLE, png_len);
    HGLOBAL dib = GlobalAlloc(GMEM_MOVEABLE, sizeof(BITMAPINFOHEADER) + rgba_len);
    void *to = file ? GlobalLock(file) : NULL;
    BITMAPINFOHEADER *head = dib ? GlobalLock(dib) : NULL;
    uint32_t ok = 0;
    if (to && head) {
        memcpy(to, png, png_len);
        *head = (BITMAPINFOHEADER){ .biSize = sizeof *head, .biWidth = (LONG)side, .biHeight = (LONG)side,
            .biPlanes = 1, .biBitCount = 32, .biCompression = BI_RGB, .biSizeImage = (DWORD)rgba_len };
        uint8_t *out = (uint8_t *)(head + 1);
        for (size_t y = side; y-- > 0;) {
            const uint8_t *in = rgba + y * side * 4;
            for (size_t x = 0; x < side; x++, in += 4, out += 4) { out[0] = in[2]; out[1] = in[1]; out[2] = in[0]; out[3] = 0; }
        }
        GlobalUnlock(file);
        GlobalUnlock(dib);
        if (OpenClipboard(NULL)) {
            if (EmptyClipboard()) {
                if (SetClipboardData(RegisterClipboardFormatW(L"PNG"), file)) { file = NULL; ok = 1; }
                if (SetClipboardData(CF_DIB, dib)) dib = NULL; else ok = 0;
            }
            CloseClipboard();
        }
    }
    if (file) GlobalFree(file);
    if (dib) GlobalFree(dib);
    return ok;
}

// Writes the command that opens a file's folder with the file selected. A path cannot hold a quote.
static int show_command(const uint8_t *path, size_t len, WCHAR *line, int room) {
    if (!len || len > 1u << 16 || memchr(path, '"', len) || memchr(path, 0, len)) return 0;
    int at = (int)GetWindowsDirectoryW(line + 1, room > 0 ? (UINT)room - 1 : 0) + 1;
    const WCHAR middle[] = L"\\explorer.exe\" /select,\"";
    int more = (int)(sizeof middle / sizeof *middle) - 1;
    if (at == 1 || at + more >= room) return 0;
    line[0] = L'"';
    memcpy(line + at, middle, sizeof middle);
    at += more;
    static WCHAR raw[32768];
    int wide = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (const char *)path, (int)len, raw, 32767);
    if (wide <= 0) return 0;
    raw[wide] = 0;
    // Explorer opens another folder when a path is relative or has a doubled slash.
    DWORD full = GetFullPathNameW(raw, (DWORD)(room - at), line + at, NULL);
    if (!full || full + 2 > (DWORD)(room - at)) return 0;
    line[at + full] = L'"';
    line[at + full + 1] = 0;
    return 1;
}

// Blood's own way asks whatever program folders open with, and shows an error box when that one is
// missing or cannot select a file. Explorer is always there.
uint32_t tinker_show_file(const uint8_t *path, size_t len) {
    static WCHAR line[32768], file[32768];
    if (!show_command(path, len, line, 32768)) return 0;
    int wide = MultiByteToWideChar(CP_UTF8, 0, (const char *)path, (int)len, file, 32767);
    file[wide] = 0;
    if (GetFileAttributesW(file) == INVALID_FILE_ATTRIBUTES) return 0;
    STARTUPINFOW start = { .cb = sizeof start };
    PROCESS_INFORMATION made;
    if (!CreateProcessW(NULL, line, NULL, NULL, FALSE, 0, NULL, NULL, &start, &made)) return 0;
    CloseHandle(made.hThread);
    CloseHandle(made.hProcess);
    return 1;
}

// Blood's window library draws on the low-power graphics chip. When the screen hangs on another
// card, the picture tears and stays torn, so the window is drawn by the processor instead. Setting
// BLOOD_UI_FORCE_WARP=0 before starting keeps the graphics chip.
// shortcut: no graphics chip on Windows, go back when Blood picks the card the screen is on.
void tinker_steady_drawing(void) {
    char seen[2];
    if (GetEnvironmentVariableA("BLOOD_UI_FORCE_WARP", seen, sizeof seen) == 0) SetEnvironmentVariableA("BLOOD_UI_FORCE_WARP", "1");
}
