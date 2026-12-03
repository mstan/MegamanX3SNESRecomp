/* Title identity and render hooks for the engine desktop host. */
#include "desktop/host_main.h"
#include "desktop/config.h"
#include "snesrecomp_rom_identity.h"
#include "snes/ppu.h"
#include "widescreen.h"
#include "x3_rtl.h"
#include "x3_display.h"
#include "x3_spc_player.h"
#include "replay_adapter.h"
#include <stdlib.h>
extern const RtlGameInfo kX3GameInfo;
#include "game_host_hooks.h"

static void prepare_frame(int dw,int dh,int *w,int *h) {
  *w=X3Display_ComputeFrameWidth(dw,dh,g_config.widescreen && !X3UseNativeFrame()); *h=224;
  int extra; X3ReplayViewport(w,&extra);
}
static void begin_frame(unsigned number) {
  (void)number; X3ConfigureWsHud();
  PpuSetWidescreenBg3Widen(g_ppu,0);
  PpuSetWidescreenLineEnhancer(g_ppu,NULL,NULL); X3ConfigureWsBgMargins();
}
void X3Display_SetWidescreenEnabled(bool enabled) { snesrecomp_desktop_set_widescreen(enabled); }
bool X3Display_IsWidescreenEnabled(void) { return g_config.widescreen; }
bool X3Display_IsWidescreenActive(void) { return g_ws_active; }
int X3Display_GetCurrentFrameWidth(void) { return snesrecomp_desktop_frame_width(); }
#ifndef MMX_DESKTOP_ENTRY
#define MMX_DESKTOP_ENTRY main
#endif
int MMX_DESKTOP_ENTRY(int argc,char **argv) {
  ConfigUseStateMenuDefaults();
  static const SnesDesktopHostGame game={
    .display_name="Mega Man X3",.window_title="Mega Man X3 (Recompiled)",
    .launcher_title="Mega Man X3 — Launcher",.region="(USA)",
    .rom_file=SNESRECOMP_ROM_FILE,.expected_sha256_hex=SNESRECOMP_ROM_EXPECTED_SHA256,
    .expected_crc32_hex=SNESRECOMP_ROM_EXPECTED_CRC32,.game_id=SNESRECOMP_ROM_GAME_ID,
    .build_version=SNESRECOMP_BUILD_VERSION,.env_prefix="MMX",.game_info=&kX3GameInfo,
    .debug_port=4384,.widescreen_supported=1,.native_widescreen=1,.state_menu_hotkeys=1,
    .simulation_hz=60.0,.create_spc_player=SmwSpcPlayer_Create,.prepare_frame=prepare_frame,
    .begin_sim_frame=begin_frame,.window_base_width=X3Display_GetWindowBaseWidth,
    .window_base_height=X3Display_GetWindowBaseHeight,.replay_session=&kX3ReplaySession,
  };
  return X3DesktopMain(&game,argc,argv);
}
