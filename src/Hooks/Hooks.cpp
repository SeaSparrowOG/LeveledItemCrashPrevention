#include "hooks.hpp"

#include "Common/FormUtils.hpp"
#include "RE/Offset.hpp"
#include "Settings/Settings.hpp"

namespace {

    template <typename T, typename U>
    concept fundamentally_same = std::is_same_v<
        std::remove_cvref_t<T>,
        std::remove_cvref_t<U>
    >;

    template <typename T>
    concept is_leveled_list = fundamentally_same<T, RE::TESLevSpell> ||
        fundamentally_same<T, RE::TESLevCharacter> ||
        fundamentally_same<T, RE::TESLevItem>;

    template <typename T> requires is_leveled_list<T>
    [[nodiscard]] inline bool leveled_list_has_room(const T* ll) noexcept {
        assert(ll);
        return ll->entries.size() < 255u;
    }

    template <typename T> requires is_leveled_list<T>
    [[nodiscard]] inline bool can_reach(const T* from, const T* to) {
        assert(from && to);

        if (from == to) {
            return true;
        }

        std::stack<const T*> remaining{};
        std::unordered_set<const T*> seen{};
        
        remaining.push(from);
        while (!remaining.empty()) {
            const auto* top = remaining.top();
            remaining.pop();
            const auto& entries = top->entries;
            if (entries.empty()) {
                continue;
            }

            for (const auto& entry : entries) {
                const auto* form = entry.form;
                const auto* formAsLL = form ? skyrim_cast<const T*>(form) : nullptr;

                if (formAsLL == to) {
                    return true;
                }

                if (formAsLL && seen.insert(formAsLL).second) {
                    remaining.push(formAsLL);
                }
            }
        }
        return false;
    }

    template <typename T> requires is_leveled_list<T>
    inline bool legal_addition(const T* ll, const RE::TESForm* form) {
        static bool dynamicGuard = Settings::General::dynamic_guard.GetValue();
        if (!dynamicGuard) [[unlikely]] {
            return true;
        }

        assert(ll);
        if (!form) {
            return true; // every snippet that would add NONE seems to guard against none, but ease of mind.
        }

        const auto type = form->GetFormType();
        if (type != T::FORMTYPE) {
            return true;
        }

        const auto* other = skyrim_cast<const T*>(form);
        if (!other) {
            return true;
        }

        const auto& entries = other->entries;
        if (entries.empty()) {
            return true;
        }

        return !can_reach<T>(other, ll);
    }

    template <typename T> requires is_leveled_list<T>
    [[nodiscard]] inline bool can_add(const T* ll, const RE::TESForm* form) {
        constexpr const char* warning = "Leveled List Crash Prevented:"\
            "\nCheck Documents/My Games/Skyrim Special Edition/SKSE/LeveledListCrashPrevention.log"\
            " for more information.\nDo not ignore this error.";

        static bool warn = Settings::General::warn.GetValue();

        if (!ll) {
            return true;
        }

        if (!leveled_list_has_room(ll)) {
            const std::string targetList = FormUtils::get_form_name(skyrim_cast<const RE::TESForm*>(ll));
            const std::string candidateForm = FormUtils::get_form_name(form);
            REX::WARN("Prevented overflow:"sv);
            REX::WARN("  - Attempted to add: {}"sv, candidateForm);
            REX::WARN("  - To: {}"sv, targetList);

            if (warn) {
                RE::DebugMessageBox(warning);
            }
            return false;
        }
        if (!legal_addition(ll, form)) {
            const std::string targetList = FormUtils::get_form_name(skyrim_cast<const RE::TESForm*>(ll));
            const std::string candidateForm = FormUtils::get_form_name(form);
            REX::WARN("Prevented circular leveled list:"sv);
            REX::WARN("  - Attempted to add: {}"sv, candidateForm);
            REX::WARN("  - To: {}"sv, targetList);

            if (warn) {
                RE::DebugMessageBox(warning);
            }
            return false;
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

    void LeveledItemPatch::AddForm(RE::TESLevItem* leveledList, 
        RE::TESBoundObject* listAsBound, 
        unsigned short level, 
        unsigned long long count, 
        RE::TESForm* toAdd)
    {
        if (!can_add(leveledList, toAdd)) {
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

    void LeveledActorPatch::AddForm(RE::TESLevCharacter* leveledList, 
        RE::TESBoundObject* listAsBound, 
        unsigned short level, 
        unsigned long long count, 
        RE::TESForm* toAdd)
    {
        if (!can_add(leveledList, toAdd)) {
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

    void LeveledSpellPatch::AddForm(RE::TESLevSpell* leveledList, 
        RE::TESBoundObject* listAsBound, 
        unsigned short level, 
        unsigned long long count, 
        RE::TESForm* toAdd)
    {
        if (!can_add(leveledList, toAdd)) {
            return;
        }
        _addForm(leveledList, listAsBound, level, count, toAdd);
    }
}