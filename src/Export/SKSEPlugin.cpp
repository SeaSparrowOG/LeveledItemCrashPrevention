#include "Common/FormUtils.hpp"
#include "Hooks/Hooks.hpp"
#include "Settings/Settings.hpp"
#include "Validation/Validation.hpp"

static void ReportAndFail(const std::string reason) {
    REX::FAIL(
        fmt::format("{} Failed to initialize - {}. Check the log at {}/{}.log for more information.",
            Plugin::NAME,
            reason,
            "Documents/My Games/Skyrim Special Edition/SKSE",
            Plugin::NAME
        )
    );
}

template <typename T> requires Validation::is_leveled_list<T>
[[nodiscard]]
static bool process_list(const T* ll) {
	assert(ll);
	bool circular = false;
	const auto& entries = ll->entries;
	for (const auto& entry : entries) {
		const auto* form = entry.form;
		if (!Validation::legal_addition<T>(ll, form)) {
			REX::WARN("    >Found circular leveled list:"sv);
			REX::WARN("      - {} -> {}"sv, 
				FormUtils::get_form_name(ll),
				FormUtils::get_form_name(form)
			);
			circular = true;
		}
	}
	return circular;
}

template <typename T> requires Validation::is_leveled_list<T>
[[nodiscard]]
static bool process_list_array(const RE::BSTArray<T*, RE::BSTArrayHeapAllocator>& array) {
	std::string identifier{};
	if constexpr (Validation::fundamentally_same<T, RE::TESLevItem>) {
		identifier = "Leveled Items";
	}
	else if constexpr (Validation::fundamentally_same<T, RE::TESLevSpell>) {
		identifier = "Leveled Spells";
	}
	else {
		identifier = "Leveled Characters";
	}

	if (array.empty()) {
		REX::INFO("  - Found no {}. This is not normal."sv, identifier);
		return true;
	}

	REX::INFO("  - Checking {} {}..."sv, array.size(), identifier);
	bool any_circular = false;
	bool any_over_limit = false;
	for (const auto* ll : array) {
		if (!ll) {
			continue;
		}

		const auto size = ll->entries.size();
		if (size > 255u) {
			REX::WARN("    >Found list {} with over 255 entries ({})"sv, 
				FormUtils::get_form_name<T>(ll), size
			);
			any_over_limit = true;
		}
		any_circular |= process_list<T>(ll);
	}
	return !any_circular && !any_over_limit;
}

static bool process_leveled_lists() {
	REX::INFO("Verifying existing Leveled Lists..."sv);
	auto* dh = RE::TESDataHandler::GetSingleton();
	if (!dh) {
		REX::ERROR("  - Failed to get the game's Data Handler."sv);
		return false;
	}

	const auto& levItems = dh->GetFormArray<RE::TESLevItem>();
	const auto& levSpells = dh->GetFormArray<RE::TESLevSpell>();
	const auto& levCharacters = dh->GetFormArray<RE::TESLevCharacter>();

	bool success = process_list_array(levItems);
	success &= process_list_array(levSpells);
	success &= process_list_array(levCharacters);
	return success;
}

static void MessageEventCallback(SKSE::MessagingInterface::Message* a_msg)
{
	switch (a_msg->type) {
	case SKSE::MessagingInterface::kDataLoaded:
		if (Settings::General::audit_lists.GetValue() && !process_leveled_lists()) {
			ReportAndFail("Found one or more circular leveled list");
		}
		REX::INFO("Startup finished, enjoy your game!"sv);
		SECTION_SEPARATOR;
		break;
	case SKSE::MessagingInterface::kPostLoadGame:
		if (Settings::General::repeat_every_load.GetValue()) {
			REX::INFO("Checking Lists on load..."sv);
			if (!process_leveled_lists()) {
				ReportAndFail("Found one or more circular leveled list");
			}
			REX::INFO("  - All good."sv);
		}
		break;
	default:
		break;
	}
}

extern "C" DLLEXPORT constinit auto SKSEPlugin_Version = []()
{
    SKSE::PluginVersionData v{};

    v.PluginVersion(Plugin::VERSION);
    v.PluginName(Plugin::NAME);
    v.AuthorName("SeaSparrow"sv);
    v.UsesAddressLibrary();
    v.UsesUpdatedStructs();

    return v;
}();

SKSE_PLUGIN_LOAD(const SKSE::LoadInterface* a_skse) {
	SKSE::InitInfo info;
	info.log = true;
	info.hook = Hooks::plugin_hooks;
	info.trampoline = Hooks::plugin_hooks;
	info.trampolineSize = Hooks::ALLOC_SIZE;

	SKSE::Init(a_skse, info);
	REX::INFO("Author: SeaSparrow"sv);

	const auto ver = a_skse->RuntimeVersion();

#ifdef SKYRIM_GOG
	static constexpr std::array<REL::Version, 4> supported = 
	{
		SKSE::RUNTIME_SSE_1_6_1130,
		SKSE::RUNTIME_SSE_1_6_1170,
		SKSE::RUNTIME_SSE_1_6_1179,
		REL::Version(1, 6, 1179, 1) // no idea what this is still
	};
#else
	static constexpr std::array<REL::Version, 2> supported = 
	{
		SKSE::RUNTIME_SSE_1_7_104,
		SKSE::RUNTIME_SSE_1_7_99
	};	
#endif

	if ((ver < SKSE::RUNTIME_SSE_LATEST) && (!std::ranges::contains(supported, ver))) {
		REX::CRITICAL("Game Version: {}"sv, ver.string());
		REX::CRITICAL("Supported Versions:"sv);
		for (const auto& allowed : supported) {
			REX::CRITICAL("  - {}"sv, allowed.string());
		}
		REX::FAIL(
			fmt::format(
				"You are using a version not supported by this plugin. Check the log at (Documents/My Games/Skyrim Special Edition/{}.log for more information."sv, 
				Plugin::NAME
			)
		);
	}

	SECTION_SEPARATOR;
	if (!Settings::Initialize()) {
		ReportAndFail("Failed to read INI settings");
	}
	SECTION_SEPARATOR;
	if (!Hooks::Install()) {
		ReportAndFail("Failed to install hooks");
	}
	SECTION_SEPARATOR;
	if (!Validation::PrepareSerialization()) {
		ReportAndFail("Failed to prepare serialization");
	}
	SECTION_SEPARATOR;

	if (!Settings::General::audit_lists.GetValue()) {
		REX::INFO("Startup finished, enjoy your game!"sv);
		SECTION_SEPARATOR;
		return true;
	}

	const auto messaging = SKSE::GetMessagingInterface();
	messaging->RegisterListener(&MessageEventCallback);

	return true;
}
