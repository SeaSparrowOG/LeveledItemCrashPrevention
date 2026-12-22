#pragma once

namespace Hooks {
    inline constexpr bool plugin_hooks = true;
    inline constexpr size_t ALLOC_SIZE = 14u * 3u;
    
    struct LeveledItemPatch {
        [[nodiscard]] static bool Install();

        static void AddForm(RE::TESLeveledList* leveledList,
            RE::TESBoundObject* listAsBound,
            unsigned short level,
            unsigned long long count,
            RE::TESForm* toAdd);

        inline static REL::Relocation<decltype(AddForm)> _addForm; 
    };
    
    struct LeveledActorPatch {
        [[nodiscard]] static bool Install();

        static void AddForm(RE::TESLeveledList* leveledList,
            RE::TESBoundObject* listAsBound,
            unsigned short level,
            unsigned long long count,
            RE::TESForm* toAdd);
            
        inline static REL::Relocation<decltype(AddForm)> _addForm; 
    };
    
    struct LeveledSpellPatch {
        [[nodiscard]] static bool Install();

        static void AddForm(RE::TESLeveledList* leveledList,
            RE::TESBoundObject* listAsBound,
            unsigned short level,
            unsigned long long count,
            RE::TESForm* toAdd);
            
        inline static REL::Relocation<decltype(AddForm)> _addForm; 
    };

    [[nodiscard]] inline bool Install() {
        REX::INFO("Installing hooks..."sv);
        bool success = LeveledItemPatch::Install();
        success &= LeveledActorPatch::Install();
        success &= LeveledSpellPatch::Install();
        return success;
    }
}