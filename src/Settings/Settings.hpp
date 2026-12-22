#pragma once

namespace Settings
{
    [[nodiscard]]
    inline bool Initialize() {
        std::string base = fmt::format("{}.ini", Plugin::NAME);
        std::string custom = fmt::format("{}_Custom.ini", Plugin::NAME);

        auto* store = REX::FIniSettingStore::GetSingleton();
        if (!store) {
            REX::CRITICAL("  >Failed to get internal INI store!"sv);
            return false;
        }

        store->Init(base.data(), custom.data());
        return true;
    }

    namespace General
    {
        inline REX::TIniSetting warn{"General", "bWarn", false};
        inline REX::TIniSetting sanitize{"General", "bSanitize", true};
        inline REX::TIniSetting dynamic_guard{"General", "bDynamicCircularListGuard", true};
        inline REX::TIniSetting sanitize_existing{"General", "bCheckForExistingCircular", true};
    }
}