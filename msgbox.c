/*
 * msgbox.c - CLI-driven Windows popup tool
 * Build: MinGW-w64 (MSYS2 UCRT64), see build.bat
 *
 * Exit codes: 1..9 = button clicked (Win32 ID* values),
 *             254  = auto-closed by --timeout,
 *             255  = bad arguments.
 */
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0601
#endif
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <stdint.h>

#ifndef GUI_BUILD
#include <fcntl.h>
#include <io.h>
#endif

#ifdef GUI_BUILD
/* GUI subsystem has no console; show messages in a box instead. */
#define OUT_MSG(txt) MessageBoxW(NULL, (txt), L"msgbox", MB_OK | MB_ICONINFORMATION)
#else
#define OUT_MSG(txt) wprintf(L"%ls\n", (txt))
#endif

static const wchar_t *g_title = L"\x63D0\x793A"; /* 提示 (escaped to stay ASCII-safe) */

static volatile int g_timed_out = 0;

/* ---- timeout: find this process's message-box dialog and close it ---- */
static BOOL CALLBACK close_our_dialog(HWND hwnd, LPARAM lParam)
{
    (void)lParam;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId()) {
        wchar_t cls[64];
        if (GetClassNameW(hwnd, cls, 64) && wcscmp(cls, L"#32770") == 0) {
            PostMessageW(hwnd, WM_CLOSE, 0, 0);
            return FALSE;
        }
    }
    return TRUE;
}

static DWORD WINAPI timeout_thread(LPVOID param)
{
    DWORD secs = (DWORD)(uintptr_t)param;
    Sleep(secs * 1000UL);
    g_timed_out = 1;
    EnumWindows(close_our_dialog, 0);
    return 0;
}

/* ---- option tables ---- */
static int parse_icon(const wchar_t *s, UINT *out)
{
    if      (!_wcsicmp(s, L"none"))      *out = 0;
    else if (!_wcsicmp(s, L"info"))      *out = MB_ICONINFORMATION;
    else if (!_wcsicmp(s, L"warn") || !_wcsicmp(s, L"warning")) *out = MB_ICONWARNING;
    else if (!_wcsicmp(s, L"error") || !_wcsicmp(s, L"stop"))   *out = MB_ICONERROR;
    else if (!_wcsicmp(s, L"question"))  *out = MB_ICONQUESTION;
    else return 0;
    return 1;
}

static int parse_buttons(const wchar_t *s, UINT *out)
{
    if      (!_wcsicmp(s, L"ok"))                *out = MB_OK;
    else if (!_wcsicmp(s, L"okcancel"))          *out = MB_OKCANCEL;
    else if (!_wcsicmp(s, L"yesno"))             *out = MB_YESNO;
    else if (!_wcsicmp(s, L"yesnocancel"))       *out = MB_YESNOCANCEL;
    else if (!_wcsicmp(s, L"retrycancel"))       *out = MB_RETRYCANCEL;
    else if (!_wcsicmp(s, L"abortretryignore"))  *out = MB_ABORTRETRYIGNORE;
    else if (!_wcsicmp(s, L"canceltrycontinue")) *out = MB_CANCELTRYCONTINUE;
    else return 0;
    return 1;
}

static void print_help(void)
{
    OUT_MSG(
        L"Usage: msgbox [options] <text>\n"
        L"       msgbox [options] <title> <text>\n"
        L"\n"
        L"Options:\n"
        L"  -t, --title <s>     title (default: 提示)\n"
        L"  -i, --icon <s>      none|info|warn|error|question\n"
        L"  -b, --buttons <s>   ok|okcancel|yesno|yesnocancel|\n"
        L"                      retrycancel|abortretryignore|\n"
        L"                      canceltrycontinue\n"
        L"  -d, --default <n>   default button 1..4\n"
        L"      --top           always on top\n"
        L"      --timeout <s>   auto-close after N seconds\n"
        L"      --dry-run       print parsed result, no popup\n"
        L"  -h, --help          this help\n"
        L"\n"
        L"Exit code = button: 1=OK 2=Cancel 3=Abort 4=Retry\n"
        L"  5=Ignore 6=Yes 7=No 9=Help | 254=timeout 255=bad args"
    );
}

static void bad_arg(const wchar_t *what)
{
#ifndef GUI_BUILD
    fwprintf(stderr, L"[msgbox] bad argument: %ls\n", what);
#else
    wchar_t buf[512];
    swprintf(buf, 512, L"Bad argument: %ls", what);
    MessageBoxW(NULL, buf, L"msgbox error", MB_ICONERROR);
#endif
}

int wmain(int argc, wchar_t *argv[])
{
#ifndef GUI_BUILD
    /* wprintf -> UTF-8 bytes, so Chinese survives pipes / redirected terminals. */
    _setmode(_fileno(stdout), _O_U8TEXT);
    _setmode(_fileno(stderr), _O_U8TEXT);
    SetConsoleOutputCP(CP_UTF8);
#endif
    UINT uType = MB_OK;
    const wchar_t *title_arg = NULL;
    const wchar_t *text = NULL;
    const wchar_t *pos[2] = { NULL, NULL };
    int npos = 0;
    DWORD timeout = 0;
    int dry_run = 0;
    int i;

    for (i = 1; i < argc; ++i) {
        wchar_t *a = argv[i];
        if (!wcscmp(a, L"-h") || !wcscmp(a, L"--help")) {
            print_help();
            return 0;
        } else if (!wcscmp(a, L"--dry-run")) {
            dry_run = 1;
        } else if (!wcscmp(a, L"-t") || !wcscmp(a, L"--title")) {
            if (++i >= argc) { bad_arg(L"missing value for --title"); return 255; }
            title_arg = argv[i];
        } else if (!wcscmp(a, L"-i") || !wcscmp(a, L"--icon")) {
            UINT v;
            if (++i >= argc) { bad_arg(L"missing value for --icon"); return 255; }
            if (!parse_icon(argv[i], &v)) { bad_arg(argv[i]); return 255; }
            uType = (uType & ~0x70u) | v;          /* icon bits = 0x10..0x40 */
        } else if (!wcscmp(a, L"-b") || !wcscmp(a, L"--buttons")) {
            UINT v;
            if (++i >= argc) { bad_arg(L"missing value for --buttons"); return 255; }
            if (!parse_buttons(argv[i], &v)) { bad_arg(argv[i]); return 255; }
            uType = (uType & ~0x0Fu) | v;          /* button bits = 0x0F */
        } else if (!wcscmp(a, L"-d") || !wcscmp(a, L"--default")) {
            if (++i >= argc) { bad_arg(L"missing value for --default"); return 255; }
            long n = wcstol(argv[i], NULL, 10);
            if (n < 1 || n > 4) { bad_arg(argv[i]); return 255; }
            uType = (uType & ~0x300u) | ((UINT)(n - 1) << 8);
        } else if (!wcscmp(a, L"--top")) {
            uType |= MB_TOPMOST;
        } else if (!wcscmp(a, L"--timeout")) {
            if (++i >= argc) { bad_arg(L"missing value for --timeout"); return 255; }
            long n = wcstol(argv[i], NULL, 10);
            if (n < 1 || n > 86400) { bad_arg(argv[i]); return 255; }
            timeout = (DWORD)n;
        } else if (a[0] == L'-' && a[1] != L'\0') {
            bad_arg(a);
            return 255;
        } else {
            if (npos < 2) pos[npos++] = a;
        }
    }

    if (title_arg) {
        g_title = title_arg;
        text = pos[0];                     /* with -t, all positionals are text */
        if (npos > 1) { bad_arg(L"too many arguments"); return 255; }
    } else if (npos == 2) {
        g_title = pos[0];
        text = pos[1];
    } else if (npos == 1) {
        text = pos[0];
    }

    if (!text || !*text) {
        bad_arg(L"missing text (use --help)");
        return 255;
    }

    if (dry_run) {
        wchar_t buf[2048];
        swprintf(buf, 2048,
                 L"[dry-run]\ntitle : %ls\ntext  : %ls\nuType : 0x%04X\ntimeout: %lu s",
                 g_title, text, uType, timeout);
        OUT_MSG(buf);
        return 0;
    }

    HANDLE hThread = NULL;
    if (timeout)
        hThread = CreateThread(NULL, 0, timeout_thread,
                               (LPVOID)(uintptr_t)timeout, 0, NULL);

    int ret = MessageBoxW(NULL, text, g_title, uType);

    if (hThread) CloseHandle(hThread);
    if (g_timed_out) return 254;
    return ret;
}
