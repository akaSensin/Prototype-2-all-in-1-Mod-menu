#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

void ModLogInit();
void ModLog(const char* fmt, ...);
void ModLogClose();
