// Checks the secret copy on a clipboard of its own, so the real one is left alone.
// clang src/native/windows_test.c -luser32 -o build/windows_test.exe
#include "windows.c"
#include <stdio.h>
#include <wchar.h>
#define CHECK(x) if (!(x)) { printf("failed: %s\n", #x); return 1; }

int main(void) {
    HWINSTA own = CreateWindowStationW(NULL, 0, WINSTA_ALL_ACCESS, NULL);
    CHECK(own && SetProcessWindowStation(own));
    const char *text = "p\xc3\xa9ss \xf0\x9f\x94\x91";
    CHECK(tinker_copy_secret((const uint8_t *)text, strlen(text)) == 1);
    CHECK(OpenClipboard(NULL));
    CHECK(IsClipboardFormatAvailable(RegisterClipboardFormatW(L"ExcludeClipboardContentFromMonitorProcessing")));
    HANDLE got = GetClipboardData(CF_UNICODETEXT);
    CHECK(got && wcscmp(GlobalLock(got), L"p\u00e9ss \U0001F511") == 0);
    CloseClipboard();

    // Two by two: red, green over blue, white. Older programs look for a bitmap, newer ones for a PNG.
    const uint8_t dots[16] = {255,0,0,255, 0,255,0,255, 0,0,255,255, 255,255,255,255};
    CHECK(tinker_copy_picture((const uint8_t *)"png", 3, dots, sizeof dots, 2) == 1);
    CHECK(tinker_copy_picture((const uint8_t *)"png", 3, dots, sizeof dots, 3) == 0);
    CHECK(OpenClipboard(NULL));
    HANDLE png = GetClipboardData(RegisterClipboardFormatW(L"PNG"));
    CHECK(png && memcmp(GlobalLock(png), "png", 3) == 0);
    HANDLE dib = GetClipboardData(CF_DIB);
    const BITMAPINFOHEADER *head = dib ? GlobalLock(dib) : NULL;
    CHECK(head && head->biWidth == 2 && head->biHeight == 2 && head->biBitCount == 32);
    // Bottom row first, blue before red.
    const uint8_t want[16] = {255,0,0,0, 255,255,255,0, 0,0,255,0, 0,255,0,0};
    CHECK(memcmp(head + 1, want, sizeof want) == 0);
    CHECK(IsClipboardFormatAvailable(CF_BITMAP));
    CloseClipboard();
    WCHAR line[600];
    const char *zip = "C:/Users/p\xc3\xa9/a, b.zip";
    CHECK(show_command((const uint8_t *)zip, strlen(zip), line, 600));
    CHECK(wcsstr(line, L"\\explorer.exe\" /select,\"C:\\Users\\p\u00e9\\a, b.zip\""));
    CHECK(show_command((const uint8_t *)"C:/x//y", 7, line, 600) && wcsstr(line, L"\"C:\\x\\y\""));
    CHECK(show_command((const uint8_t *)"y.zip", 5, line, 600) && wcsstr(line, L":\\") && !wcsstr(line, L"\"y.zip\""));
    CHECK(!show_command((const uint8_t *)"C:/a\" b", 7, line, 600));
    CHECK(!show_command((const uint8_t *)zip, strlen(zip), line, 30));
    CHECK(tinker_show_file((const uint8_t *)"C:/no such file", 15) == 0);
    SetEnvironmentVariableA("BLOOD_UI_FORCE_WARP", "0");
    tinker_steady_drawing();
    char seen[4] = "";
    GetEnvironmentVariableA("BLOOD_UI_FORCE_WARP", seen, sizeof seen);
    CHECK(strcmp(seen, "0") == 0);
    SetEnvironmentVariableA("BLOOD_UI_FORCE_WARP", NULL);
    tinker_steady_drawing();
    GetEnvironmentVariableA("BLOOD_UI_FORCE_WARP", seen, sizeof seen);
    CHECK(strcmp(seen, "1") == 0);
    puts("ok");
    return 0;
}
