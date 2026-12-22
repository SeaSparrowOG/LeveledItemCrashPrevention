#include "hooks.hpp"

#include "Common/FormUtils.hpp"
#include "RE/Offset.hpp"
#include "Settings/Settings.hpp"
#include "Validation/Validation.hpp"

namespace {
    template <typename T> requires Validation::is_leveled_list<T>
    void log_overflow(const RE::TESForm* form, const T* ll) {
        static bool warn = Settings::General::warn.GetValue();

        const std::string targetList = FormUtils::get_form_name(skyrim_cast<const RE::TESForm*>(ll));
        const std::string candidateForm = FormUtils::get_form_name(form);
        REX::WARN("Prevented overflow:"sv);
        REX::WARN("  - Attempted to add: {}"sv, candidateForm);
        REX::WARN("  - To: {}"sv, targetList);

        if (warn) {
            std::string message = fmt::format("Leveled List Crash Fix:\n"\
                "Prevent a crash. Check the log for more information.\n"\
                "Attempted to add {} to {} while it had 255 entries."sv,
                    candidateForm,
                    targetList
                );
            RE::DebugMessageBox(message.data());
        }
    }
    
    template <typename T> requires Validation::is_leveled_list<T>
    void log_circular(const RE::TESForm* form, const T* ll) {
        static bool warn = Settings::General::warn.GetValue();

        const std::string targetList = FormUtils::get_form_name(skyrim_cast<const RE::TESForm*>(ll));
        const std::string candidateForm = FormUtils::get_form_name(form);
        REX::WARN("Prevented circular list:"sv);
        REX::WARN("  - Attempted to add: {}"sv, candidateForm);
        REX::WARN("  - To: {}"sv, targetList);

        if (warn) {
            std::string message = fmt::format(
                "Leveled List Crash Fix:\n"\
                "Prevent a circular leveled list. Check the log for more information.\n"\
                "Attempted to add {} to {}."sv,
                    candidateForm,
                    targetList
                );
            RE::DebugMessageBox(message.data());
        }
    }

    template <typename T> requires Validation::is_leveled_list<T>
    [[nodiscard]]
    inline bool can_add(const T* ll, const RE::TESForm* form) {
        static bool dynamic_guard = Settings::General::dynamic_guard.GetValue();

        const bool roomLeft = Validation::leveled_list_has_room<T>(ll);
        if (!roomLeft) {
            log_overflow(form, ll);
            return false;
        }

        if (dynamic_guard) {
            const bool circular = Validation::legal_addition<T>(ll, form);
            if (circular) {
                log_circular(form, ll);
                return false;
            }
        }
        return true;
    }
}

namespace Hooks {
    bool LeveledItemPatch::Install() {
        REX::INFO("  - Installing Leveled Item patch..."sv);

        const auto hooksite = RE::LeveledItems::AddForm;
        if (!hooksite.match()) {
            REX::WARN("    >Failed to match expected pattern (\"E8\") at hooksite."sv);
            return false;
        }

        _addForm = hooksite.hook(AddForm);
        return true;
    }

    void LeveledItemPatch::AddForm(RE::TESLeveledList* leveledList, 
        RE::TESBoundObject* listAsBound, 
        unsigned short level, 
        unsigned long long count, 
        RE::TESForm* toAdd)
    {
        if (leveledList && !can_add(leveledList, toAdd)) {
            return;
        }
        _addForm(leveledList, listAsBound, level, count, toAdd);
    }

    bool LeveledActorPatch::Install() {
        REX::INFO("  - Installing Leveled Actor patch..."sv);

        const auto hooksite = RE::LeveledActors::AddForm;
        if (!hooksite.match()) {
            REX::WARN("    >Failed to match expected pattern (\"E8\") at hooksite."sv);
            return false;
        }

        _addForm = hooksite.hook(AddForm);
        return true;
    }

    void LeveledActorPatch::AddForm(RE::TESLeveledList* leveledList, 
        RE::TESBoundObject* listAsBound, 
        unsigned short level, 
        unsigned long long count, 
        RE::TESForm* toAdd)
    {
        if (leveledList && !can_add(leveledList, toAdd)) {
            return;
        }
        _addForm(leveledList, listAsBound, level, count, toAdd);
    }

    bool LeveledSpellPatch::Install() {
        REX::INFO("  - Installing Leveled Spell patch..."sv);

        const auto hooksite = RE::LeveledSpells::AddForm;
        if (!hooksite.match()) {
            REX::WARN("    >Failed to match expected pattern (\"E8\") at hooksite."sv);
            return false;
        }

        _addForm = hooksite.hook(AddForm);
        return true;
    }

    void LeveledSpellPatch::AddForm(RE::TESLeveledList* leveledList, 
        RE::TESBoundObject* listAsBound, 
        unsigned short level, 
        unsigned long long count, 
        RE::TESForm* toAdd)
    {
        if (leveledList && !can_add(leveledList, toAdd)) {
            return;
        }
        _addForm(leveledList, listAsBound, level, count, toAdd);
    }
}