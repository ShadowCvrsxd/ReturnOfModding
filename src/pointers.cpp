#include "pointers.hpp"

#include "hooks/hooking.hpp"
#include "memory/all.hpp"
#include "rorr/gm/CObjectGM.hpp"
#include "rorr/gm/ObjectEventPerform_hook.hpp"
#include "rorr/rorr_pointers_layout_info.hpp"

namespace big
{
	auto pointers::get_rorr_batch()
	{
		// clang-format off

                auto batch_and_hash = memory::make_batch(
        // Game Maker Version
        memory::signature{"GMV", "E8 ? ? ? ? 48 39 35", [](memory::handle ptr)
        {
            g_pointers->m_rorr.m_gamemaker_version_major = ptr.sub(15).as<int*>();
        }},
        // Code_Function_GET_the_function
        memory::signature{"CFGTF", "3B 0D ? ? ? ? 7F 3F", [](memory::handle ptr)
        {
            g_pointers->m_rorr.m_code_function_GET_the_function = ptr.as<gm::Code_Function_GET_the_function_t>();
            g_pointers->m_rorr.m_code_function_GET_the_function_function_count = ptr.add(2).rip().as<int*>();
        }},
        // Code_Execute
        memory::signature{"CE", "E8 ? ? ? ? FF C6 48 83 C3 04 ?", [](memory::handle ptr)
        {
            g_pointers->m_rorr.m_code_execute = ptr.add(1).rip().as<gm::Code_Execute>();
        }},
        // Object_Event_Perform
        memory::signature{"OEP", "48 89 5C 24 ? 56 57 41 54 48 83 EC 20 83 79", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_object_event_perform = ptr.as<gm::ObjectEventPerform>();
        }},
        // Builtin Variables
        memory::signature{"BV", "48 89 6C 24 18 48 89 74 24 20 57 48 83 EC 20 48 63 05", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_builtin_variables = ptr.add(85).rip().as<gm::RVariableRoutine*>();
            g_pointers->m_rorr.m_builtin_variable_count = ptr.add(18).rip().as<int*>();
        }},
        // CRoom
        memory::signature{"CR", "48 B8 ? ? ? ? ? ? ? ? 41 C7 40 ? ? ? ? ? 49 89 00 48 8B 05", [](memory::handle ptr)
        {
            g_pointers->m_rorr.m_croom = ptr.add(23).rip().as<gm::CRoom**>();
        }},
        // CInstance constructor
        memory::signature{"CIC", "48 89 5C 24 ? 48 89 74 24 ? 48 89 4C 24 ? 57 48 83 EC ? 0F 29 74 24 ? 0F 29 7C 24", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_cinstance_ctor = ptr.as<gm::CInstance_ctor>();
        }},
        // CInstance deconstructor
        memory::signature{"CID", "48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 57 48 83 EC ? 8B F2", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_cinstance_dctor = ptr.as<gm::CInstance_dctor>();
        }},
        // CObjectGM Add Instance
        memory::signature{"COGMAI", "48 89 5C 24 ? 57 48 83 EC ? 48 8B D9 48 8B FA 48 83 C1 ? E8 ? ? ? ? 48 85 DB 74 ? 48 89 74 24", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_cobjectgm_add_instance = ptr.as<gm::CObjectGM_AddInstance>();
        }},
        // CObjectGM Remove Instance
        memory::signature{"COGMRI", "48 89 5C 24 ? 57 48 83 EC ? 48 8B D9 48 8B FA 48 83 C1 ? E8 ? ? ? ? 48 85 DB 74 ? 66 90", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_cobjectgm_remove_instance = ptr.as<gm::CObjectGM_RemoveInstance>();
        }},
        // YYSetString
        memory::signature{"YYSS", "48 89 5C 24 ? 48 89 6C 24 ? 56 57 41 56 48 83 EC ? 48 8B FA 4C 8B F1 B9", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_yysetstring = ptr.as<YYSetStr>();
        }},
        // FREE_RValue_Pre
        memory::signature{"FRP", "74 34 83 F8 01", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_free_rvalue_pre = ptr.sub(0x1D).as<FREE_RVal_Pre>();
        }},
        // COPY_RValue_do__Post
        memory::signature{"CRDP", "E9 ? ? ? ? 48 8B 02 49 89 00", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_copy_rvalue_do_post = ptr.add(1).rip().as<COPY_RValue_do__Post_t>();
        }},
        memory::signature{"GCCH", "48 85 C9 74 ? 8B 49 ? 8B 05", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_GCCollectHint = ptr.as<GCCollectHint_t>();
        }},
        // Debug Console Output
        memory::signature{"DCO", "48 8B 0D ? ? ? ? 48 8D 15 ? ? ? ? 48 8B 01 FF 50 ? 48 8B 74 24 ? 48 8B 5C 24 ? 48 8B 7C 24", [](memory::handle ptr)
        {
            auto instance = ptr.add(3).rip().as<__int64**>();
				g_pointers->m_rorr.m_debug_console_output = (*((void(__fastcall**)(void*, const char*, ...)) * instance[0] + 2));
        }},
        // IO_UpdateM
        memory::signature{"IOUM", "48 8B CF 89 05", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_io_update_m = ptr.sub(0x8A).as<gm::IO_UpdateM_t>();
        }},
        // Script_Data
        memory::signature{"SD", "E8 ? ? ? ? 33 C9 0F B7 D3", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_script_data = ptr.add(1).rip().as<gm::Script_Data_t>();
        }},
        // StructCreate
        memory::signature{"SC", "48 8B D9 45 33 C9 33 C9", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_struct_create = ptr.sub(0x6).as<gm::StructCreate_t>();
        }},
        // ShaderCreate
        memory::signature{"ShC", "E8 ? ? ? ? 84 C0 75 ? 48 83 BB ? ? ? ? ? 75", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_shader_create = ptr.add(1).rip().as<gm::ShaderCreate_t>();
        }},
        // in FindShaderByName
        memory::signature{"FSBN", "44 8B 1D ? ? ? ? 45 33 C9 48 8B D9", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_shader_amount = ptr.add(3).rip().as<int*>();
                g_pointers->m_rorr.m_shader_pool = ptr.add(18).add(3).rip().as<YYShader***>();
        }},
        // MemoryManager::ReAlloc
        memory::signature{"MMRA", "48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 57 41 54 41 55 41 56 41 57 48 83 EC ? 45 8B F9 4D 8B E0 4C 8B F2", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_memorymanager_realloc = ptr.as<gm::MemoryManager::ReAlloc>();
        }},
        // MemoryManager::Free
        memory::signature{"MMF", "48 85 C9 0F 84 ? ? ? ? 53 48 83 EC ? 48 8B D9 80 F2", [](memory::handle ptr)
        {
            g_pointers->m_rorr.m_memorymanager_free = ptr.as<gm::MemoryManager::Free>();
        }},
        // MemoryManager::Alloc
        memory::signature{"MMA", "48 89 5C 24 ? 57 48 81 EC ? ? ? ? 0F 29 B4 24 ? ? ? ? 48 8B 05 ? ? ? ? 48 33 C4 48 89 84 24 ? ? ? ? 48 8B D9", [](memory::handle ptr)
        {
            g_pointers->m_rorr.m_memorymanager_alloc = ptr.as<gm::MemoryManager::Alloc>();
        }},
        //NativeShaderCreateFromHeader
        memory::signature{"NSCFH", "E8 ? ? ? ? 48 89 43 ? 48 8B CB E8 ? ? ? ? 48 8B CB", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_gen_shader_data_header = ptr.add(1).rip().as<gm::GenShaderDataHeader_t>();
				g_pointers->m_rorr.m_native_shader_gen_cbuf = ptr.add(12).add(1).rip().as<gm::NativeShaderGenCBuf_t>();
				g_pointers->m_rorr.m_native_shader_create = ptr.add(20).add(1).rip().as<gm::NativeShaderCreate_t>();
                g_pointers->m_rorr.m_free_shader_data_header = ptr.add(0x1A7).add(1).rip().as<gm::FreeShaderDataHeader_t>();
				g_pointers->m_rorr.m_native_shader_amount = ptr.add(0x2D4).add(2).rip().as<int*>();
				g_pointers->m_rorr.m_native_shader_pool = ptr.add(0x2F6).add(3).rip().as<YYNativeShader***>();
        }},
        // GetSaveFileName
        memory::signature{"GSFN", "40 55 41 54 41 55 41 56 41 57 48 83 EC ? 48 8D 6C 24 ? 48 89 5D ? 48 89 75 ? 48 89 7D ? 48 8B 05 ? ? ? ? 48 33 C5 48 89 45 ? 4D 8B E0", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_get_save_file_name = ptr.as<gm::GetSaveFileName_t>();
        }},
        // save_file_serialize
        memory::signature{"SFS", "48 89 5C 24 ? 48 89 74 24 ? 48 89 7C 24 ? 4C 89 44 24 ? 55 41 54 41 55 41 56 41 57 48 8D AC 24 ? ? ? ? 48 81 EC ? ? ? ? 45 8B E9 49 8B D8", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_save_file_serialize = ptr.as<gm::save_file_serialize_t>();
        }},
        // save_file_deserialize
        memory::signature{"SFD", "48 8B C4 44 89 48 ? 4C 89 40 ? 48 8B 50 ? 48 89 48 ? 53 56 57 41 54 41 55 41 56 41 57 48 81 EC ? ? ? ? 0F 29 70 ? 49 8B D8", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_save_file_deserialize = ptr.as<gm::save_file_deserialize_t>();
        }},
        // json_parse
        memory::signature{"JP", "41 57 48 83 EC ? 4C 8B F9 48 8B 4C 24", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_json_parse = ptr.as<gm::json_parse_t>();
        }},
        // struct YYGMLFuncs near * g_GMLFuncs
        memory::signature{"GMLF", "E8 ? ? ? ? 48 8B 0D ? ? ? ? 8B 41 14", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_GMLFuncs = ptr.add(1).rip().add(0x31).rip().as<YYGMLFuncs*>();
        }},
        // YYSetScriptRef
        memory::signature{"YYSSR", "48 89 5C 24 ? 48 89 74 24 ? 48 89 7C 24 ? 41 56 48 83 EC ? 49 8B F8 48 8B F2", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_YYSetScriptRef = ptr.as<YYSetScriptRef_t>();
        }},
        // CreateSwapChain
        memory::signature{"CSC", "4C 8B DC 55 53 48 8D 6C 24 ? 48 81 EC ? ? ? ? 48 8B 05", [](memory::handle ptr)
        {
				g_pointers->m_rorr.m_CreateSwapChain = ptr.as<void*>();
        }},
        // g_ObjectHash
        memory::signature{"GOH", "48 8B 0D ? ? ? ? 48 63 51 ? 48 8B 01 48 23 D3", [](memory::handle ptr)
        {
				g_pointers->m_rorr.g_ObjectHash = ptr.add(3).rip().as<CObjectHashMap<CObjectGM>**>();
        }},
        // g_InstanceCount
        memory::signature{"GIC", "8B 1D ? ? ? ? FF C3", [](memory::handle ptr)
        {
				g_pointers->m_rorr.g_InstanceCount = ptr.add(2).rip().as<uint32_t*>();
        }}
        ); // don't leave a trailing comma at the end
		// clang-format on
		return batch_and_hash;
	}

	void pointers::load_pointers_from_cache(const cache_file& cache_file, const uintptr_t pointer_to_cacheable_data_start, const memory::module& mem_region)
	{
		// fill pointers instance fields by reading the file data into it

		LOG(INFO) << "Loading pointers instance from cache";

		// multiple things here:
		// - iterate each cacheable field of the pointers instance
		// - add the base module address to the current offset retrieved from the cache
		// - assign that ptr to the pointers field
		// - fields whose offset is 0 (signature not found) or that fall outside the module
		//   stay null, so hook registration guards skip them instead of detouring garbage
		m_rorr = rorr_pointers{};

		uintptr_t* cache_data = reinterpret_cast<uintptr_t*>(cache_file.data());

		const size_t field_count_from_cache = cache_file.data_size() / sizeof(uintptr_t);
		LOG(INFO) << "Pointers cache: Loading " << field_count_from_cache << " fields from the cache";

		uintptr_t* field_ptr = reinterpret_cast<uintptr_t*>(pointer_to_cacheable_data_start);
		for (size_t i = 0; i < field_count_from_cache; i++)
		{
			uintptr_t offset = cache_data[i];
			uintptr_t ptr    = offset + mem_region.begin().as<uintptr_t>();

			if (offset == 0)
			{
				LOG(WARNING) << "Skipping zero offset from pointers cache for field " << i;
			}
			else if (mem_region.contains(memory::handle(ptr)))
			{
				*field_ptr = ptr;
			}
			else
			{
				LOG(ERROR) << "Just tried to load from cache a pointer supposedly within the rorr module range but "
				              "isn't! Offset from start of pointers instance: "
				           << (reinterpret_cast<uintptr_t>(field_ptr) - reinterpret_cast<uintptr_t>(this));
			}

			field_ptr++;
		}
	}

	pointers::pointers() :
	    m_rorr_pointers_cache(g_file_manager.get_project_file("./cache/rorr_pointers.bin"))
	{
		g_pointers = this;

		const auto mem_region = memory::module("Risk of Rain Returns.exe");

		const auto rorr_batch_and_hash = pointers::get_rorr_batch();
		const cstxpr_str rorr_batch_name{"RORR"};
		write_to_cache_or_read_from_cache<
			rorr_pointers_layout_info::offset_of_cache_begin_field,
			rorr_pointers_layout_info::offset_of_cache_end_field
		>(
			rorr_batch_name,
			rorr_batch_and_hash.m_hash,
			rorr_batch_and_hash.m_batch,
			m_rorr_pointers_cache,
			mem_region);
	}

	pointers::~pointers()
	{
		g_pointers = nullptr;
	}
} // namespace big
