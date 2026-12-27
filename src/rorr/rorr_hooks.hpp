#pragma once
#include "rorr/gm/CInstance_hooks.hpp"
#include "rorr/gm/Code_Execute_hook.hpp"
#include "rorr/gm/ObjectEventPerform_hook.hpp"
#include "rorr/gm/debug_console.hpp"
#include "rorr/gm/GetSaveFileName_hook.hpp"
#include "rorr/gm/inputs.hpp"
#include "rorr/gm/save_file_serialize_hook.hpp"

namespace big::rorr
{
	inline void init_hooks()
	{
		hooking::detour_hook_helper::add<&gm::hook_debug_console_output>("DCO", reinterpret_cast<void*>(g_pointers->m_rorr.m_debug_console_output));

		hooking::detour_hook_helper::add<&gm::hook_Code_Execute>("CE", reinterpret_cast<void*>(g_pointers->m_rorr.m_code_execute));
		
		hooking::detour_hook_helper::add<&gm::hook_ObjectEventPerform>("OEP", reinterpret_cast<void*>(g_pointers->m_rorr.m_object_event_perform));

		hooking::detour_hook_helper::add<&gm::hook_CInstance_ctor>("CIC", reinterpret_cast<void*>(g_pointers->m_rorr.m_cinstance_ctor));
		hooking::detour_hook_helper::add<&gm::hook_CInstance_dctor>("CID", reinterpret_cast<void*>(g_pointers->m_rorr.m_cinstance_dctor));

		hooking::detour_hook_helper::add<&gm::hook_CObjectGM_AddInstance>("COGMAI", reinterpret_cast<void*>(g_pointers->m_rorr.m_cobjectgm_add_instance));
		hooking::detour_hook_helper::add<&gm::hook_CObjectGM_RemoveInstance>("COGMRI", reinterpret_cast<void*>(g_pointers->m_rorr.m_cobjectgm_remove_instance));

		hooking::detour_hook_helper::add<&gm::hook_IO_UpdateM>("IOUM", reinterpret_cast<void*>(g_pointers->m_rorr.m_io_update_m));

		hooking::detour_hook_helper::add<&gm::hook_GetSaveFileName>("GSFN", reinterpret_cast<void*>(g_pointers->m_rorr.m_get_save_file_name));

		hooking::detour_hook_helper::add<&gm::hook_save_file_serialize>("SFS", reinterpret_cast<void*>(g_pointers->m_rorr.m_save_file_serialize));
		hooking::detour_hook_helper::add<&gm::hook_save_file_deserialize>("SFD", reinterpret_cast<void*>(g_pointers->m_rorr.m_save_file_deserialize));
		hooking::detour_hook_helper::add<&gm::hook_json_parse>("JP", reinterpret_cast<void*>(g_pointers->m_rorr.m_json_parse));
	}
} // namespace big::rorr
