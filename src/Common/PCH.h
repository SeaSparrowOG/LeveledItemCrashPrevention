#pragma once

#include "RE/Skyrim.h"
#include "SKSE/SKSE.h"
#include "REX/REX.h"

#include <expected>
#include <unordered_set>

#include <spdlog/sinks/basic_file_sink.h>

#include "Plugin.h"

#ifndef NDEBUG
#define LOG_DEBUG(msg, ...) REX::DEBUG(msg, ##__VA_ARGS__)
#else
#define LOG_DEBUG(msg, ...)
#endif

#define SECTION_SEPARATOR REX::INFO("======================================================================"sv)

using namespace std::literals;

#define DLLEXPORT __declspec(dllexport)