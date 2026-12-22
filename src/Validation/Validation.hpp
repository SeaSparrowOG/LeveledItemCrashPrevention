#pragma once

namespace Validation
{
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
    [[nodiscard]] 
    static inline bool leveled_list_has_room(const T* ll) noexcept {
        assert(ll);
        return ll->entries.size() < 255u;
    }

    template <typename T> requires is_leveled_list<T>
    [[nodiscard]]
    static inline bool legal_addition(const T* ll, const RE::TESForm* form) {
        assert(ll);
        if (!form) {
            return true;
        }

        const auto type = form->GetFormType();
        if (type != T::FORMTYPE) {
            return true;
        }

        const auto* other = skyrim_cast<const T*>(form);
        if (!other) {
            return true;
        }

        if (other == ll) {
            return true;
        }

        std::stack<const T*> remaining{};
        std::unordered_set<const T*> seen{};
        
        remaining.push(other);
        while (!remaining.empty()) {
            const auto* top = remaining.top();
            remaining.pop();

            const auto& entries = top->entries;
            if (entries.empty()) {
                continue;
            }

            for (const auto& entry : entries) {
                const auto* entryForm = entry.form;
                const auto* entryAsLL = entryForm ? skyrim_cast<const T*>(entryForm) : nullptr;

                if (entryAsLL == ll) {
                    return false;
                }

                if (entryAsLL && seen.insert(entryAsLL).second) {
                    remaining.push(entryAsLL);
                }
            }
        }
        return true;
    }

    /// @brief Heya reader. This isn't implemented, and likely *won't* be for some time.
    /// @brief The goal of this class is to keep track of actions within a save, and if there is
    /// @brief repetition across saves, notify the user. There are some kinks to work out.
    class Historian : public REX::TSingleton<Historian>
    {
    public:
        void RecordTransaction(RE::FormID targetListID, RE::FormID addition);

        bool Save(SKSE::SerializationInterface* intfc);
        bool Revert(SKSE::SerializationInterface* intfc);
        bool Load(SKSE::SerializationInterface* intfc);
    };

    [[nodiscard]]
    inline static void SaveCallback(SKSE::SerializationInterface* intfc) {
        auto* historian = Historian::GetSingleton();
        if (!historian) {
            REX::ERROR("Save Call: Failed to get internal Historian!"sv);
        }
        if (!historian->Save(intfc)) {
            REX::CRITICAL("Save Call: Failed to revert."sv);
        }
    }

    [[nodiscard]]
    inline static void LoadCallback(SKSE::SerializationInterface* intfc) {
        auto* historian = Historian::GetSingleton();
        if (!historian) {
            REX::ERROR("Load Call: Failed to get internal Historian!"sv);
        }
        if (!historian->Load(intfc)) {
            REX::CRITICAL("Load Call: Failed to revert."sv);
        }
    }

    [[nodiscard]]
    inline static void RevertCallback(SKSE::SerializationInterface* intfc) {
        auto* historian = Historian::GetSingleton();
        if (!historian) {
            REX::ERROR("Revert Call: Failed to get internal Historian!"sv);
        }
        if (!historian->Revert(intfc)) {
            REX::CRITICAL("Revert Call: Failed to revert."sv);
        }
    }

    [[nodiscard]] inline bool PrepareSerialization() {
        constexpr std::uint32_t SERDE_ID = 'LLCF';

        REX::INFO("Setting up serialization callback..."sv);

        auto* serde = SKSE::GetSerializationInterface();
        if (!serde) {
            REX::CRITICAL("  - Failed to get SKSE's serialization interface."sv);
            return false;
        }

        serde->SetUniqueID(SERDE_ID);
        serde->SetSaveCallback(SaveCallback);
        serde->SetLoadCallback(LoadCallback);
        serde->SetRevertCallback(RevertCallback);
        return true;
    }
}