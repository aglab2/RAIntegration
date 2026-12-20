#pragma once

#include <stddef.h>

#ifdef __cplusplus
#include <cstring>
#include <ctime>
#include <cwchar>
#include <string>

#include <condition_variable>
#include <thread>

#include <math.h>

// #define NOMINMAX
// #include <windows.h>
// #include <intsafe.h>

#define __MINGW_INTSAFE_BODY(operation, x, y, overflow)	\
{ \
  if (__builtin_##operation##_overflow(x, y, result)) \
  { \
      *result = overflow; \
      return -1; \
  } \
  return 0; \
}

#define __MINGW_INTSAFE_MATH(name, type, operation) \
    static inline int name(type x, type y, type * result) \
    __MINGW_INTSAFE_BODY(operation, x, y, ~0)

__MINGW_INTSAFE_MATH(UIntMult, unsigned, mul)

#ifndef _NODISCARD
#define _NODISCARD [[nodiscard]]
#endif
#ifndef __FUNC__
#define __FUNC__ __func__
#endif
#ifndef __fallthrough
#define __fallthrough [[fallthrough]]
#endif
#ifndef _FALLTHROUGH
#define _FALLTHROUGH [[fallthrough]]
#endif
#define IsolationAwareCleanup() ((void)0)

#define _strnicmp strncasecmp
#define _stricmp strcasecmp
#define _wcsicmp wcscasecmp
#define _wcsnicmp wcsncasecmp

template<size_t N, typename... A>
inline int sprintf_s(char (&buf)[N], const char* fmt, A... a) { return snprintf(buf, N, fmt, a...); }
template<typename... A>
inline int sprintf_s(char* buf, size_t n, const char* fmt, A... a) { return snprintf(buf, n, fmt, a...); }
template<size_t N, typename... A>
inline int swprintf_s(wchar_t (&buf)[N], const wchar_t* fmt, A... a) { return swprintf(buf, N, fmt, a...); }
template<typename... A>
inline int swprintf_s(wchar_t* buf, size_t n, const wchar_t* fmt, A... a) { return swprintf(buf, n, fmt, a...); }

inline int localtime_s(std::tm* out, const std::time_t* t) { return localtime_r(t, out) ? 0 : 1; }
inline int gmtime_s(std::tm* out, const std::time_t* t) { return gmtime_r(t, out) ? 0 : 1; }

inline int wctomb_s(int* status, char* dst, size_t dstSize, wchar_t wc)
{
    std::mbstate_t st{};
    char tmp[16];
    size_t n = std::wcrtomb(tmp, wc, &st);
    if (n == static_cast<size_t>(-1)) { if (status) *status = -1; return 1; }
    if (dst && n <= dstSize) std::memcpy(dst, tmp, n);
    if (status) *status = static_cast<int>(n);
    return 0;
}

inline std::string RA_FSPATH(const std::wstring& src)
{
    const wchar_t *p = src.c_str();
    mbstate_t st = {};
    size_t len = wcsrtombs(nullptr, &p, 0, &st);
    if (len == (size_t)-1) return {};
    std::string out(len, '\0');
    p = src.c_str();
    st = {};
    wcsrtombs(out.data(), &p, len + 1, &st);
    return out;
}

#endif
