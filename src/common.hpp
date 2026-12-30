#ifndef COMMON_INC
#define COMMON_INC

// clang-format off

#include <sdkddkver.h>
#include <winsock2.h>
#include <windows.h>

#include <cinttypes>
#include <cstddef>
#include <cstdint>

#include <chrono>
#include <ctime>

#include <filesystem>
#include <fstream>
#include <iostream>
#include <iomanip>

#include <atomic>
#include <mutex>
#include <thread>

#include <memory>
#include <new>

#include <sstream>
#include <string>
#include <string_view>

#include <algorithm>
#include <functional>
#include <utility>

#include <set>
#include <stack>
#include <vector>

#include <typeinfo>
#include <type_traits>

#include <exception>
#include <stdexcept>

#include <any>
#include <optional>
#include <variant>

#include <format>
#include <nlohmann/json.hpp>

#include "logger/logger.hpp"
#include "lua/sol_include.hpp"
#include "rom/rom.hpp"

// clang-format on

namespace big
{
	using namespace std::chrono_literals;

	inline HMODULE g_hmodule{};

	inline HANDLE g_main_thread{};
	inline DWORD g_main_thread_id{};

	inline std::atomic_bool g_abort{false};
	inline std::atomic_bool g_running{false};

	inline bool env_enabled(const char* name)
	{
		const auto* v = std::getenv(name);
		return v && v[0] && v[0] != '0';
	}

	inline bool env_hook_disabled(const char* name)
	{
		const auto* v = std::getenv("ROM_DISABLE_HOOK");
		if (!v)
		{
			return false;
		}
		const std::string_view list(v);
		const std::string_view needle(name);
		size_t pos = 0;
		while (pos < list.size())
		{
			const auto end = list.find_first_of(",; ", pos);
			const auto tok = list.substr(pos, end == std::string_view::npos ? end : end - pos);
			if (tok == needle)
			{
				return true;
			}
			if (end == std::string_view::npos)
			{
				break;
			}
			pos = list.find_first_not_of(",; ", end);
		}
		return false;
	}

	inline constexpr auto g_target_window_class_name = "YYGameMakerYY";
} // namespace big

#endif
