#include "desktop/host_main.h"
#include "desktop/config.h"
#include "common_cpu_infra.h"
#include "starfox_settings.h"
#include "starfox_mods.h"
#include "starfox_spc_player.h"
#include "snes/ppu.h"
#include "snes/ppu_widescreen.h"
#include "snesrecomp_rom_identity.h"
#include <math.h>
extern const RtlGameInfo kStarFoxGameInfo;
static void prepare(int dw,int dh,int *w,int *h) {
  int extra = g_starfox_settings.widescreen_extra;
  if (!g_config.widescreen) extra=0;
  else if(g_starfox_settings.widescreen_fit && dw>0 && dh>0) {
    int width=(int)lround(224.0*dw/dh);
    if(width<256) width=256; if(width>800) width=800;
    extra=(width-256)/2;
  }
  g_ws_extra=extra; g_ws_active=extra!=0;
  *w=256+2*extra; *h=224;
}
static double rate(double refresh) { (void)refresh; return g_starfox_settings.presentation_fps; }
static int base_width(int width) { return width; }
static void viewport(int w,int h,int dw,int dh,SnesDisplayViewport *out) {
  *out=SnesDisplayAspect_FitViewport((double)w/h,dw,dh);
}
int main(int argc,char **argv) {
  StarFoxSettingsRegister();
  const SnesDesktopHostGame game={
    .display_name="Star Fox",.window_title="Star Fox",.launcher_title="Star Fox",
    .region="USA",.rom_file=SNESRECOMP_ROM_FILE,
    .expected_sha256_hex=SNESRECOMP_ROM_EXPECTED_SHA256,.expected_crc32_hex=SNESRECOMP_ROM_EXPECTED_CRC32,
    .game_id="starfox-us",.build_version=SNESRECOMP_BUILD_VERSION,.env_prefix="SF",
    .sram_path="saves/starfox.srm",.game_info=&kStarFoxGameInfo,.num_players=1,.debug_port=4381,
    .widescreen_supported=1,.state_menu_hotkeys=1,.rewind_settings=1,.in_game_launcher=1,
    .native_widescreen=0,.create_spc_player=StarFoxSpcPlayer_Create,
    .after_config=StarFoxSettingsApply,.prepare_frame=prepare,.presentation_hz=rate,
    .window_base_width=base_width,.compute_viewport=viewport,
#ifdef RECOMP_LAUNCHER
    .mods_provider=StarFoxLauncherModsProvider,
#endif
  };
  return snesrecomp_desktop_main(&game,argc,argv);
}
