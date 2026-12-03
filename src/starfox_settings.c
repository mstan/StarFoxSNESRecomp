#include "starfox_settings.h"
#include "desktop/config.h"
#include "desktop/host_main.h"
#include "execution_mode.h"
#include "util.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

StarFoxSettings g_starfox_settings = {
  .enhanced_renderer = true, .widescreen_fit = true, .widescreen_extra = 71,
  .widescreen_hud = true, .widescreen_hud_oam_slots = 10,
  .widescreen_hud_oam_height = 224, .widescreen_hud_left_end = 64,
  .widescreen_hud_right_start = 192, .widescreen_hud_bg_y0 = 161,
  .widescreen_hud_bg_y1 = 225, .god_nuke = true, .presentation_fps = 60,
  .arwing64_supersample = 2, .arwing64_sfx = true
};
int StarFoxSettingsDisplayMode(const char *value) {
  struct { const char *name; int extra; } modes[] = {
    {"Off",0}, {"4:3",0}, {"16:10",52}, {"16:9",71}, {"21:9",132}, {"32:9",272}
  };
  if (StringEqualsNoCase(value, "Fit") || StringEqualsNoCase(value, "Fit to screen")) {
    g_starfox_settings.widescreen_fit = true;
    g_starfox_settings.widescreen_extra = 71;
    g_config.widescreen = true;
    return 1;
  }
  for (size_t i=0; i<sizeof(modes)/sizeof(modes[0]); ++i) {
    if (!StringEqualsNoCase(value, modes[i].name)) continue;
    g_starfox_settings.widescreen_fit = false;
    g_starfox_settings.widescreen_extra = modes[i].extra;
    g_config.widescreen = modes[i].extra != 0;
    return 1;
  }
  return 0;
}
const char *StarFoxSettingsDisplayValue(void) {
  if (g_starfox_settings.widescreen_fit) return "Fit";
  switch (g_starfox_settings.widescreen_extra) {
  case 0: return "Off"; case 52: return "16:10"; case 132: return "21:9";
  case 272: return "32:9"; default: return "16:9";
  }
}
static int parse_legacy_width(void *data, const char *value);
static int parse_display(void *data, const char *value) {
  (void)data;
  if (value[0] >= '0' && value[0] <= '4' && !value[1]) {
    static const char *modes[] = {"Off","16:9","16:10","21:9","32:9"};
    return StarFoxSettingsDisplayMode(modes[value[0]-'0']);
  }
  static const char *aliases[] = {"standard_4_3","widescreen_16_9","widescreen_16_10","ultrawide_21_9","super_ultrawide_32_9"};
  static const char *modes[] = {"Off","16:9","16:10","21:9","32:9"};
  for (int i=0;i<5;++i) if(StringEqualsNoCase(value,aliases[i])) return StarFoxSettingsDisplayMode(modes[i]);
  if (!strncmp(value,"pixels:",7)) value += 7;
  return parse_legacy_width(data, value);
}
static int format_display(const void *data, char *out, size_t capacity) {
  (void)data;
  if (!g_config.widescreen) return snprintf(out, capacity, "Off") > 0;
  if (!g_starfox_settings.widescreen_fit) {
    /* Retain arbitrary legacy numeric gutter widths as well as named modes. */
    switch(g_starfox_settings.widescreen_extra) {
    case 0: case 52: case 71: case 132: case 272:
      return snprintf(out,capacity,"%s",StarFoxSettingsDisplayValue()) > 0;
    default: return snprintf(out, capacity, "pixels:%u", g_starfox_settings.widescreen_extra) > 0;
    }
  }
  return snprintf(out, capacity, "Fit") > 0;
}
static int parse_legacy_width(void *data, const char *value) {
  (void)data;
  if (StarFoxSettingsDisplayMode(value)) return 1;
  char *end;
  long n = strtol(value, &end, 10);
  if (end == value || *end || n < 0 || n > 272) return 0;
  g_starfox_settings.widescreen_extra = n;
  g_starfox_settings.widescreen_fit = false;
  g_config.widescreen = n != 0;
  return 1;
}
static int parse_color(void *data, const char *value) {
  static const char *names[] = {"Original","White","Green","Blue","Red","Yellow","Cyan","Magenta","Orange"};
  for (int i=0; i<kCrosshairColor_Count; ++i) if (StringEqualsNoCase(value,names[i])) {
    *(uint8_t *)data = i; return 1;
  }
  char *end; long n = strtol(value,&end,10);
  if (end==value || *end || n<0 || n>=kCrosshairColor_Count) return 0;
  *(uint8_t *)data=n; return 1;
}
static int parse_fps(void *data, const char *value) {
  static const int rates[] = {20,30,60,90,120,240,360,480};
  char *end; long n=strtol(value,&end,10);
  if (end==value || *end) return 0;
  for(size_t i=0;i<sizeof(rates)/sizeof(rates[0]);++i) if(n==rates[i]) {
    *(uint16_t *)data=n; return 1;
  }
  return 0;
}
#define B(section,key,type,field) {section,key,SNES_CONFIG_##type,&g_starfox_settings.field,0,NULL,NULL}
static const SnesConfigBinding bindings[] = {
  {"Graphics","Widescreen",SNES_CONFIG_U16,&g_starfox_settings.widescreen_extra,0,parse_legacy_width,NULL},
  {"Graphics","DisplayMode",SNES_CONFIG_U16,&g_starfox_settings.widescreen_extra,0,parse_display,format_display},
  B("Graphics","EnhancedRenderer",BOOL,enhanced_renderer),
  B("Graphics","WidescreenHud",BOOL,widescreen_hud),
  B("Graphics","WidescreenHudOamFirstSlot",U8,widescreen_hud_oam_first_slot),
  B("Graphics","WidescreenHudOamSlots",U8,widescreen_hud_oam_slots),
  B("Graphics","WidescreenHudOamHeight",U8,widescreen_hud_oam_height),
  B("Graphics","WidescreenHudLeftEnd",U8,widescreen_hud_left_end),
  B("Graphics","WidescreenHudRightStart",U8,widescreen_hud_right_start),
  B("Graphics","WidescreenHudBgY0",U8,widescreen_hud_bg_y0),
  B("Graphics","WidescreenHudBgY1",U8,widescreen_hud_bg_y1),
  {"Graphics","CrosshairColor",SNES_CONFIG_U8,&g_starfox_settings.crosshair_color,0,parse_color,NULL},
  B("Features","GodMode",BOOL,god_mode), B("Features","GodNuke",BOOL,god_nuke),
  B("Features","Arwing64",BOOL,arwing64_enabled),
  {"Features","Arwing64Rom",SNES_CONFIG_STRING,g_starfox_settings.arwing64_rom_path,sizeof(g_starfox_settings.arwing64_rom_path),NULL,NULL},
  B("Features","Arwing64Supersample",U8,arwing64_supersample),
  B("Features","Arwing64Sfx",BOOL,arwing64_sfx),
  {"General","PresentationFPS",SNES_CONFIG_U16,&g_starfox_settings.presentation_fps,0,parse_fps,NULL},
  B("General","ShowFPS",BOOL,show_fps)
};
#undef B
void StarFoxSettingsRegister(void) { ConfigSetBindings(bindings, sizeof(bindings)/sizeof(bindings[0])); }
void StarFoxSettingsApply(void) {
  /* Legacy config values cannot switch the named native/reference build. */
  g_starfox_settings.enhanced_renderer =
      snesrecomp_execution_optimized_allowed(snesrecomp_execution_policy());
  if (g_starfox_settings.crosshair_color >= kCrosshairColor_Count) g_starfox_settings.crosshair_color=0;
  g_config.display_perf_title = g_starfox_settings.show_fps;
  if (g_starfox_settings.arwing64_supersample < 1 || g_starfox_settings.arwing64_supersample > 4)
    g_starfox_settings.arwing64_supersample = 2;
}
