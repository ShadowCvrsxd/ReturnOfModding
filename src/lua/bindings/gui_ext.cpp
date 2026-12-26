#include "gui_ext.hpp"

#include <lua/bindings/gui.hpp>

namespace lua::gui_ext
{
	static bool is_open()
	{
		return false;
	}

	static void toggle()
	{
	}

	static void reshow_onboarding()
	{
	}

	void bind(sol::table& state)
	{
		lua::gui::g_on_is_open = is_open;
		lua::gui::g_on_toggle  = toggle;

		auto ns = state["gui"].get_or_create<sol::table>();
		ns["reshow_onboarding"] = reshow_onboarding;
	}
} // namespace lua::gui_ext
