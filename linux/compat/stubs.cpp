#include <initguid.h>
#include <windows.h>
#include <shlobj.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <commdlg.h>
#include <mmsystem.h>
#include <wincodec.h>

#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <string>

// TODO: HACK!
extern "C" int rc_snprintf(char* buffer, size_t size, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int r = vsnprintf(buffer, size, format, args);
    va_end(args);
    return r;
}
