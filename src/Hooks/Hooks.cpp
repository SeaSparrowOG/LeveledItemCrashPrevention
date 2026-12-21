#include "hooks.h"

#include "RE/Offset.h"

namespace Hooks {
    bool Install() {
        REX::INFO("Installing hooks..."sv);

        bool success = true;
        REX::INFO("  - Installing Leveled Items hook..."sv);
        success &= AddFormHook<RE::TESLevItem>::Install(RE::Offset::LevItems_AddForm, 0x56);
        REX::INFO("  - Installing Leveled Characters hook..."sv);
        success &= AddFormHook<RE::TESLevCharacter>::Install(RE::Offset::LevActors_AddForm, 0x56);
        REX::INFO("  - Installing Leveled Spells hook..."sv);
        success &= AddFormHook<RE::TESLevSpell>::Install(RE::Offset::LevSpells_AddForm, 0x56);
        REX::INFO("Finished installing hooks."sv);
        return success;
    }
}