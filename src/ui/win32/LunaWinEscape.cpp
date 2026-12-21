#include "LunaWinEscape.hh"

#include <string.h>

namespace ra {
namespace ui {
namespace win32 {
namespace luna {

static LunaWinEscapeApi s_pWinEscapeApi{};

void SetWinEscapeApi(const LunaWinEscapeApi* pApi) noexcept
{
    s_pWinEscapeApi = LunaWinEscapeApi{};
    if (pApi == nullptr)
        return;

    const size_t nSize = (pApi->size < sizeof(s_pWinEscapeApi)) ? pApi->size : sizeof(s_pWinEscapeApi);
    memcpy(&s_pWinEscapeApi, pApi, nSize);
    s_pWinEscapeApi.size = sizeof(s_pWinEscapeApi);
}

const LunaWinEscapeApi& GetWinEscapeApi() noexcept
{
    return s_pWinEscapeApi;
}

} // namespace luna
} // namespace win32
} // namespace ui
} // namespace ra
