#pragma once

namespace RE
{
	template <std::size_t SIZE, REX::TStaticString CODE>
    struct HookSite
    {
        REL::ID        id;
        std::ptrdiff_t offset;

        [[nodiscard]]
        std::uintptr_t address() const {
            const REL::Relocation<std::uintptr_t> target{ id, offset };
            return target.address();
        }

        [[nodiscard]] bool match() const {
            return REL::Pattern<CODE>().match(address());
        }

        template <typename FUNC>
        [[nodiscard]] auto hook(FUNC func) const {
            auto& trampoline = REL::GetTrampoline();
            return trampoline.write_call<SIZE>(address(), func);
        }
    };

	namespace LeveledActors
	{
		inline static HookSite<5u, "E8"> AddForm{ REL::ID(55954), 0x56};
	}
	namespace LeveledItems
	{
		inline static HookSite<5u, "E8"> AddForm{ REL::ID(55965), 0x56};
	}
	namespace LeveledSpells
	{
		inline static HookSite<5u, "E8"> AddForm{ REL::ID(55976), 0x56};
	}
}