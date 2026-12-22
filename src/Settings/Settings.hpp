#pragma once

namespace Settings
{    
    [[nodiscard]]
    inline bool Initialize() {
        REX::INFO("Initializing INI Settings..."sv);
        std::string base = fmt::format(R"(.\Data\SKSE\Plugins\{}.ini)", Plugin::NAME);
        std::string custom = fmt::format(R"(.\Data\SKSE\Plugins\{}_Custom.ini)", Plugin::NAME);
        auto* store = REX::FIniSettingStore::GetSingleton();
        if (!store) {
            REX::CRITICAL("  >Failed to get internal INI store!"sv);
            return false;
        }

        store->Init(base.data(), custom.data());
        store->Load();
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