#pragma once
#include <stdbool.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
enum {
  kCrosshairColor_Original, kCrosshairColor_White, kCrosshairColor_Green,
  kCrosshairColor_Blue, kCrosshairColor_Red, kCrosshairColor_Yellow,
  kCrosshairColor_Cyan, kCrosshairColor_Magenta, kCrosshairColor_Orange,
  kCrosshairColor_Count
};
typedef struct StarFoxSettings {
  bool enhanced_renderer, widescreen_fit, widescreen_hud;
  uint16_t widescreen_extra, presentation_fps;
  uint8_t widescreen_hud_oam_first_slot, widescreen_hud_oam_slots;
  uint8_t widescreen_hud_oam_height, widescreen_hud_left_end, widescreen_hud_right_start;
  uint8_t widescreen_hud_bg_y0, widescreen_hud_bg_y1, crosshair_color;
  bool god_mode, god_nuke, arwing64_enabled, arwing64_sfx, show_fps;
  uint8_t arwing64_supersample;
  char arwing64_rom_path[1024];
} StarFoxSettings;
extern StarFoxSettings g_starfox_settings;
void StarFoxSettingsRegister(void);
void StarFoxSettingsApply(void);
int StarFoxSettingsDisplayMode(const char *value);
const char *StarFoxSettingsDisplayValue(void);
#ifdef __cplusplus
}
#endif
