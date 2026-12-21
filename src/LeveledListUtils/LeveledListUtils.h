#pragma once

namespace LeveledListUtils
{
	bool IsObjectList(const RE::TESBoundObject* form);
	std::string GetListEDID(RE::FormID id);

	bool CanReachList(const RE::TESLeveledList* from, const RE::TESLeveledList* to);
	bool IsAddIllegal(const RE::TESBoundObject* target, const RE::TESBoundObject* toAdd);
}