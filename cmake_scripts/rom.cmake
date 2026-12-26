include(FetchContent)

set(LUA_USE_LUAJIT false)
set(LUA_GIT_HASH 5d708c3f9cae12820e415d4f89c9eacbe2ab964b) # https://github.com/lua/lua/releases/tag/v5.4.4

add_compile_definitions(
    "IMGUI_USER_CONFIG=\"${SRC_DIR}/gui/imgui_config.hpp\""
)

FetchContent_Declare(
	rom
	GIT_REPOSITORY https://github.com/ShadowCvrsxd/ReturnOfModdingBase.git
	GIT_TAG 4d2fa8dd60e33cbc8fecc6cfa0cd381329b39028
)
FetchContent_MakeAvailable(rom)

# Workaround: PolyHook missing #include <iterator>
if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(PolyHook_2 PRIVATE -include iterator)
endif()
