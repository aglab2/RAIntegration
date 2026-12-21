#ifndef RA_UI_WIN32_LUNAWINESCAPE_HH
#define RA_UI_WIN32_LUNAWINESCAPE_HH
#pragma once

#include <stddef.h>
#include <stdint.h>

struct LunaWinEscapeFilter
{
    const char* name;       // e.g. "N64 ROMs"
    const char* extensions; // e.g. "*.z64;*.n64"
};

struct LunaWinEscapeApi
{
    uint32_t size; // sizeof(LunaWinEscapeApi)

    void (*OpenNativeFor)(const char* path);

    size_t (*OpenFileDialog)(void* hwndOwner, int32_t fileMustExist,
        const LunaWinEscapeFilter* filters, int32_t filtersCount, const char* initialDir,
        char* out, size_t outSize);

    size_t (*SaveFileDialog)(void* hwndOwner,
        const LunaWinEscapeFilter* filters, int32_t filtersCount,
        const char* defaultName, const char* initialDir,
        char* out, size_t outSize);

    size_t (*ChooseDirectory)(void* hwndOwner, const wchar_t* title, const char* initialDir,
        char* out, size_t outSize);
};

#include <optional>
#include <string>

namespace ra {
namespace ui {
namespace win32 {
namespace luna {

void SetWinEscapeApi(const LunaWinEscapeApi* pApi) noexcept;
const LunaWinEscapeApi& GetWinEscapeApi() noexcept;

template<typename TCall>
std::optional<std::string> RunDialog(TCall fCall)
{
    constexpr size_t nMaxPathUtf8 = 32767 * 3 + 1;
    std::string sBuffer(nMaxPathUtf8, '\0');
    const size_t nLength = fCall(sBuffer.data(), sBuffer.size());
    if (nLength == 0 || nLength >= sBuffer.size())
        return std::nullopt;

    sBuffer.resize(nLength);
    return sBuffer;
}

} // namespace luna
} // namespace win32
} // namespace ui
} // namespace ra

#endif // !RA_UI_WIN32_LUNAWINESCAPE_HH
