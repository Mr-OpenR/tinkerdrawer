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
