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
#define ROM_ADD_HOOK(NAME, FN, PTR)                                                                                    \
	if (!big::env_hook_disabled(NAME))                                                                                   \
	{                                                                                                                  \
		if (const auto target = reinterpret_cast<void*>(PTR))                                                            \
		{                                                                                                              \
			hooking::detour_hook_helper::add<&gm::FN>(NAME, target);                                                  \
		}                                                                                                              \
		else                                                                                                           \
		{                                                                                                              \
			LOG(WARNING) << "Skipping hook '" << NAME << "': target pointer is null.";                              \
		}                                                                                                              \
	}

	inline void init_hooks()
	{
		ROM_ADD_HOOK("DCO", hook_debug_console_output, g_pointers->m_rorr.m_debug_console_output);
		ROM_ADD_HOOK("CE", hook_Code_Execute, g_pointers->m_rorr.m_code_execute);
		ROM_ADD_HOOK("OEP", hook_ObjectEventPerform, g_pointers->m_rorr.m_object_event_perform);
		ROM_ADD_HOOK("CIC", hook_CInstance_ctor, g_pointers->m_rorr.m_cinstance_ctor);
		ROM_ADD_HOOK("CID", hook_CInstance_dctor, g_pointers->m_rorr.m_cinstance_dctor);
		ROM_ADD_HOOK("COGMAI", hook_CObjectGM_AddInstance, g_pointers->m_rorr.m_cobjectgm_add_instance);
		ROM_ADD_HOOK("COGMRI", hook_CObjectGM_RemoveInstance, g_pointers->m_rorr.m_cobjectgm_remove_instance);
		ROM_ADD_HOOK("IOUM", hook_IO_UpdateM, g_pointers->m_rorr.m_io_update_m);
		ROM_ADD_HOOK("GSFN", hook_GetSaveFileName, g_pointers->m_rorr.m_get_save_file_name);
		ROM_ADD_HOOK("SFS", hook_save_file_serialize, g_pointers->m_rorr.m_save_file_serialize);
		ROM_ADD_HOOK("SFD", hook_save_file_deserialize, g_pointers->m_rorr.m_save_file_deserialize);
		ROM_ADD_HOOK("JP", hook_json_parse, g_pointers->m_rorr.m_json_parse);
	}
#undef ROM_ADD_HOOK
} // namespace big::rorr
