cmake_minimum_required(VERSION 3.20)
project(MegaManX3SNESRecomp LANGUAGES C CXX)
set(SNESRECOMP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/snesrecomp" CACHE PATH "snesrecomp checkout")
set(RECOMP_UI_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/recomp-ui" CACHE PATH "recomp-ui checkout")
include("${SNESRECOMP_ROOT}/cmake/SnesGame.cmake")
snesrecomp_add_game(MegaManX3SNESRecomp TIER2
    SOURCES src/main.c src/gen_stubs.c src/x3_display.c src/x3_display_view.c src/x3_cpu_infra.c src/x3_rtl.c src/x3_spc_player.c src/replay_adapter.c src/x3_coop.c src/x3_coop_runtime.c src/x3_coop_render.c src/x3_coop_view.c src/x3_coop_present.c src/x3_coop_hud.c src/x3_coop_menu.c src/x3_native_resources.c src/mods/x3_widescreen_plugin.c src/mods/x3_coop_plugin.c
    IDENTITY_SOURCES src/replay_adapter.c)
include(CTest)
if(BUILD_TESTING)
    include(tests/build.cmake)
endif()
