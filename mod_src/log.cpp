#include "log.h"
#include <cstdarg>
#include <cstdio>
#include <share.h>

static CRITICAL_SECTION g_logCs;
static bool g_csInit = false;
static FILE* g_logFile = nullptr;

void ModLogInit() {
    if (!g_csInit) {
        InitializeCriticalSection(&g_logCs);
        g_csInit = true;
    }
    EnterCriticalSection(&g_logCs);
    if (!g_logFile) {
        char path[MAX_PATH] = {};
        GetModuleFileNameA(nullptr, path, MAX_PATH);
        char* slash = strrchr(path, '\\');
        if (slash) {
            lstrcpyA(slash + 1, "SensinPrototype2Mod.log");
        } else {
            lstrcpyA(path, "SensinPrototype2Mod.log");
        }
        g_logFile = _fsopen(path, "w", _SH_DENYNO);
        if (g_logFile) {
            SYSTEMTIME st{};
            GetLocalTime(&st);
            fprintf(g_logFile, "[%04d-%02d-%02d %02d:%02d:%02d] Sensin Prototype 2 Mod v1.3.0 initialized\n",
                st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
            fflush(g_logFile);
        }
    }
    LeaveCriticalSection(&g_logCs);
}

void ModLog(const char* fmt, ...) {
    if (!g_csInit) return;
    EnterCriticalSection(&g_logCs);
    if (g_logFile) {
        SYSTEMTIME st{};
        GetLocalTime(&st);
        fprintf(g_logFile, "[%02d:%02d:%02d.%03d] ", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
        va_list args;
        va_start(args, fmt);
        vfprintf(g_logFile, fmt, args);
        va_end(args);
        fprintf(g_logFile, "\n");
        fflush(g_logFile);
    }
    LeaveCriticalSection(&g_logCs);
}

void ModLogClose() {
    if (!g_csInit) return;
    EnterCriticalSection(&g_logCs);
    if (g_logFile) {
        fprintf(g_logFile, "Log closed.\n");
        fclose(g_logFile);
        g_logFile = nullptr;
    }
    LeaveCriticalSection(&g_logCs);
    DeleteCriticalSection(&g_logCs);
    g_csInit = false;
}
