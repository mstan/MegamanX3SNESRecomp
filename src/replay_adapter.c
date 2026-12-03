#include "replay_adapter.h"
#include "common_rtl.h"
#include "desktop/config.h"
#include "desktop/host_main.h"
#include "snes/snes.h"
#include "snes/ppu.h"
#include "widescreen.h"
#include <stdio.h>
#include <string.h>
#ifndef SNESRECOMP_GAME_BUILD_ID
#define SNESRECOMP_GAME_BUILD_ID "dev"
#endif
static int playback_width = 256;
static bool viewport_known;
static uint8_t oam[sizeof(((Ppu *)0)->oam)+sizeof(((Ppu *)0)->highOam)];
void X3ReplayViewport(int *width, int *extra) {
  if (SnesReplaySessionPlaying() && viewport_known) { *width=playback_width; *extra=(playback_width-256)/2; }
}
static unsigned policy(void) {
  return g_config.widescreen | snesrecomp_desktop_new_renderer()<<2 |
      g_config.no_sprite_limits<<3 | rtl_apu_extended_frame_timing()<<5;
}
static bool encode(char *out,size_t capacity) {
  return snprintf(out,capacity,"%02x %d 0",policy(),snesrecomp_desktop_frame_width())<(int)capacity;
}
static const char *apply(const char *fields) {
  unsigned flags; int width,peer; char tail;
  if(sscanf(fields,"%x %d %d %c",&flags,&width,&peer,&tail)!=3 || (flags&~45u) ||
      width<256 || width>256+2*kWsExtraMax || (width&1) || peer!=0) return "invalid input/settings record";
  g_config.widescreen=(flags&1)!=0; snesrecomp_desktop_set_new_renderer((flags&4)!=0);
  g_config.no_sprite_limits=(flags&8)!=0;
  if(flags&32) RtlEnableExtendedFrameTiming();
  if(!!(flags&32)!=rtl_apu_extended_frame_timing()) return "different frame timing mode";
  playback_width=width; viewport_known=true; return NULL;
}
static void parts(SnesReplayPart out[4]) {
  memcpy(oam,g_ppu->oam,sizeof(g_ppu->oam));
  memcpy(oam+sizeof(g_ppu->oam),g_ppu->highOam,sizeof(g_ppu->highOam));
  out[0]=(SnesReplayPart){g_ram,0x20000};
  out[1]=(SnesReplayPart){g_ppu->cgram,sizeof(g_ppu->cgram)};
  out[2]=(SnesReplayPart){oam,sizeof(oam)};
  out[3]=(SnesReplayPart){g_ppu->vram,sizeof(g_ppu->vram)};
}
const SnesReplaySessionGame kX3ReplaySession = {
  .tag="mmx3",.env_prefix="MMX",.magic="MMX3REPLAY",.format=4,
  .build=SNESRECOMP_GAME_BUILD_ID,.fallback_folder="MegaManX3SNESRecomp",.snapshot_limit=2*1024*1024,
  .recording_feature_id="megaman-x3.replay-recording",
  .encode_settings=encode,.apply_settings=apply,.frame_parts=parts,
};
