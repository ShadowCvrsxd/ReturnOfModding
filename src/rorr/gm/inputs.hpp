#pragma once

namespace gm
{
	using IO_UpdateM_t = void (*)();

	inline void hook_IO_UpdateM()
	{
		big::g_hooking->get_original<hook_IO_UpdateM>()();
	}
} // namespace gm
