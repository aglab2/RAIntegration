#define _GNU_SOURCE
#include <dlfcn.h>
#include <windows.h>
#include <stdlib.h>

extern BOOL WINAPI DllMain( HINSTANCE hinst, DWORD reason, LPVOID reserved );

extern int dows_dll_register(const char* name, void* dllMain, HMODULE hm);
__attribute__((visibility("hidden"))) IMAGE_DOS_HEADER __ImageBase;

static int _key = 0;

__attribute__((constructor))
static void _enter()
{
    Dl_info info;
    if (!dladdr((void *)_enter, &info))
        abort();

    _key = dows_dll_register(info.dli_fname, (void*) DllMain, (HMODULE) &__ImageBase);
}
