#include "starfox_mods.h"
#if defined(RECOMP_LAUNCHER)
#include "starfox_settings.h"
#include "desktop/config.h"
#include "desktop/host_main.h"
#include "desktop/settings_mod.h"
#include "util.h"
#include "mods/arwing64/sf64_rom.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct StarFoxLauncherModsContext { char error[256]; } StarFoxLauncherModsContext;
static StarFoxLauncherModsContext context;
static void mod_copy(char *dst,size_t n,const char *src) { if(dst&&n) snprintf(dst,n,"%s",src?src:""); }
enum {
  kStarFoxModFeature_EnhancedWidescreen,
  kStarFoxModFeature_CrosshairColor,
  kStarFoxModFeature_GodMode,
  kStarFoxModFeature_GodNuke,
  kStarFoxModFeature_PresentationFps,
  kStarFoxModFeature_ShowFps,
  kStarFoxModFeature_Arwing64,
  kStarFoxModFeature_Count,
};
static const SnesSettingChoice kDisplayModeChoices[] = {
  { "Fit", "Fit to screen" },
  { "16:10", "Widescreen 16:10" },
  { "16:9", "Widescreen 16:9" },
  { "21:9", "Ultrawide 21:9" },
  { "32:9", "Super Ultrawide 32:9" },
};

static const SnesSettingChoice kCrosshairChoices[] = {
  { "Original", "Original" },
  { "White", "White" },
  { "Green", "Green" },
  { "Blue", "Blue" },
  { "Red", "Red" },
  { "Yellow", "Yellow" },
  { "Cyan", "Cyan" },
  { "Magenta", "Magenta" },
  { "Orange", "Orange" },
};

static const SnesSettingChoice kPresentationFpsChoices[] = {
  { "20", "20 FPS" },
  { "30", "30 FPS" },
  { "60", "60 FPS" },
  { "90", "90 FPS" },
  { "120", "120 FPS" },
  { "240", "240 FPS" },
  { "360", "360 FPS" },
  { "480", "480 FPS" },
};
static const SnesSettingChoice kArwingSupersampleChoices[] = {
  { "1", "Off (1x)" },
  { "2", "2x supersampling" },
  { "3", "3x supersampling" },
  { "4", "4x supersampling" },
};

static const SnesSettingOption ws[] = {{"mode","Aspect ratio","Viewport width","Fit",kDisplayModeChoices,5}};
static const SnesSettingOption color[] = {{"color","Color","Crosshair tint","Original",kCrosshairChoices,9}};
static const SnesSettingOption fps[] = {{"fps","FPS","Presentation cadence","60",kPresentationFpsChoices,8}};
static const SnesSettingChoice audio[] = {{"1","On"},{"0","Off"}};
static const SnesSettingOption arwing[] = {
  {"supersample","Anti-aliasing","Host-rendered Arwing","2",kArwingSupersampleChoices,4},
  {"sfx","Star Fox 64 audio","Arwing sound effects","1",audio,2}
};
static const SnesSettingFeature features[] = {
  {"starfox.enhanced-widescreen","enhanced_widescreen","Widescreen","0.1.0","Adapted from DisplayMode in starfox-enhanced; selects the separate "
    "native renderer output width. Disabling this returns to Authentic 4:3.",ws,1,"Display"},
  {"starfox.crosshair-color","crosshair_color","Crosshair Color","0.1.0","Tint the reticle and cockpit Super FX HUD crosshair color.",color,1,"Gameplay"},
  {"starfox.god-mode","god_mode","God Mode","0.1.0","Keep player invulnerability and bomb stock active during gameplay.",NULL,0,"Gameplay"},
  {"starfox.god-nuke","god_nuke","God Nuke","0.1.0","Let held R turn a fired smart bomb into an immediate room-wide nuke.",NULL,0,"Gameplay"},
  {"starfox.presentation-fps","presentation_fps","Presentation FPS","0.1.0","Choose the host presentation cadence while keeping simulation timing fixed.",fps,1,"Presentation"},
  {"starfox.show-fps","show_fps","Show FPS","0.1.0","Show the measured host presentation rate in the window title.",NULL,0,"Presentation"},
  {"starfox.arwing64","arwing64","Star Fox 64 Arwing","0.1.0","Replace the Super FX player ship with the Star Fox 64 Arwing (model, "
    "wing damage, engine glow, barrel-roll shield and sound effects). "
    "Requires your own Star Fox 64 (USA) Rev A / v1.1 ROM; assets are "
    "extracted into arwing64_cache next to the game and never redistributed.",arwing,2,"Character"},
};

static int feature_enabled(void *ctx, int index) {
  (void)ctx;
  switch (index) {
  case kStarFoxModFeature_EnhancedWidescreen:
    return g_config.widescreen;
  case kStarFoxModFeature_CrosshairColor:
    return g_starfox_settings.crosshair_color != kCrosshairColor_Original;
  case kStarFoxModFeature_GodMode: return g_starfox_settings.god_mode;
  case kStarFoxModFeature_GodNuke: return g_starfox_settings.god_nuke;
  case kStarFoxModFeature_PresentationFps:
    return g_starfox_settings.presentation_fps != 60;
  case kStarFoxModFeature_ShowFps: return g_starfox_settings.show_fps;
  case kStarFoxModFeature_Arwing64: return g_starfox_settings.arwing64_enabled;
  default: return false;
  }
}
static int enable(void *ctx,int fi,int enabled) {
  StarFoxLauncherModsContext *mod_ctx = (StarFoxLauncherModsContext *)ctx;
  if (mod_ctx) mod_ctx->error[0] = 0;
  switch (fi) {
  case kStarFoxModFeature_EnhancedWidescreen:
    g_starfox_settings.widescreen_extra = enabled ? 71 : 0;
    g_starfox_settings.enhanced_renderer = enabled != 0;
    break;
  case kStarFoxModFeature_CrosshairColor:
    g_starfox_settings.crosshair_color =
        enabled ? kCrosshairColor_Green : kCrosshairColor_Original;
    break;
  case kStarFoxModFeature_GodMode:
    g_starfox_settings.god_mode = enabled != 0;
    break;
  case kStarFoxModFeature_GodNuke:
    g_starfox_settings.god_nuke = enabled != 0;
    break;
  case kStarFoxModFeature_PresentationFps:
    g_starfox_settings.presentation_fps = enabled ? 120 : 60;
    break;
  case kStarFoxModFeature_ShowFps:
    g_starfox_settings.show_fps = enabled != 0;
    break;
  case kStarFoxModFeature_Arwing64:
    if (enabled && !g_starfox_settings.arwing64_rom_path[0]) {
      if (mod_ctx)
        mod_copy(mod_ctx->error, sizeof(mod_ctx->error),
                 "Select your Star Fox 64 (USA) v1.1 ROM first.");
      return 0;
    }
    g_starfox_settings.arwing64_enabled = enabled != 0;
    break;
  default:
    return 0;
  }
  g_config.widescreen = g_starfox_settings.widescreen_extra != 0;
  StarFoxSettingsApply();
  return 1;

}
static int write_option(void *ctx,int fi,const char *option_id,const char *value) {
  if (!option_id || !value) return 0;
  StarFoxLauncherModsContext *mod_ctx = (StarFoxLauncherModsContext *)ctx;
  if (mod_ctx) mod_ctx->error[0] = 0;
  if (fi == kStarFoxModFeature_EnhancedWidescreen &&
      StringEqualsNoCase(option_id, "mode")) {
    if (StringEqualsNoCase(value, "Fit")) {
      g_starfox_settings.enhanced_renderer = true;
      g_starfox_settings.widescreen_fit = true;
      g_config.widescreen = true;
      return 1;
    } else if (StringEqualsNoCase(value, "16:10")) {
      g_starfox_settings.widescreen_extra = 52;
      g_starfox_settings.enhanced_renderer = true;
    } else if (StringEqualsNoCase(value, "16:9")) {
      g_starfox_settings.widescreen_extra = 71;
      g_starfox_settings.enhanced_renderer = true;
    } else if (StringEqualsNoCase(value, "21:9")) {
      g_starfox_settings.widescreen_extra = 132;
      g_starfox_settings.enhanced_renderer = true;
    } else if (StringEqualsNoCase(value, "32:9")) {
      g_starfox_settings.widescreen_extra = 272;
      g_starfox_settings.enhanced_renderer = true;
    } else {
      return 0;
    }
    g_config.widescreen = true;
    g_starfox_settings.widescreen_fit = false;
    return 1;
  }
  if (fi == kStarFoxModFeature_Arwing64 && StringEqualsNoCase(option_id, "sfx")) {
    if (strcmp(value, "0") && strcmp(value, "1")) return 0;
    g_starfox_settings.arwing64_sfx = !strcmp(value, "1"); return 1;
  }
  if (fi == kStarFoxModFeature_Arwing64 &&
      StringEqualsNoCase(option_id, "supersample")) {
    char *end = NULL;
    long v = strtol(value, &end, 10);
    if (end == value || v < 1 || v > 4) return 0;
    g_starfox_settings.arwing64_supersample = (uint8)v;
    return 1;
  }
  if (fi == kStarFoxModFeature_CrosshairColor &&
      StringEqualsNoCase(option_id, "color")) {
    for (int i = 0; i < (int)countof(kCrosshairChoices); i++) {
      if (StringEqualsNoCase(value, kCrosshairChoices[i].value)) {
        g_starfox_settings.crosshair_color = (uint8)i;
        return 1;
      }
    }
    return 0;
  }
  if (fi == kStarFoxModFeature_PresentationFps &&
      StringEqualsNoCase(option_id, "fps")) {
    const int fps = atoi(value);
    for (int i = 0; i < (int)countof(kPresentationFpsChoices); i++) {
      if (fps == atoi(kPresentationFpsChoices[i].value)) {
        g_starfox_settings.presentation_fps = (uint16)fps;
        return 1;
      }
    }
  }
  return 0;

}
static int read_option(void *ctx,int fi,const char *option,char *out,size_t capacity) {
  (void)ctx;
  if(fi==kStarFoxModFeature_EnhancedWidescreen) { mod_copy(out,capacity,StarFoxSettingsDisplayValue()); return 1; }
  if(fi==kStarFoxModFeature_CrosshairColor) { mod_copy(out,capacity,kCrosshairChoices[g_starfox_settings.crosshair_color].value); return 1; }
  if(fi==kStarFoxModFeature_PresentationFps) return snprintf(out,capacity,"%u",g_starfox_settings.presentation_fps)>0;
  if(fi==kStarFoxModFeature_Arwing64) return snprintf(out,capacity,"%u",!strcmp(option,"sfx")?g_starfox_settings.arwing64_sfx:g_starfox_settings.arwing64_supersample)>0;
  return 0;
}
static int save(void *ctx) { (void)ctx; StarFoxSettingsApply(); WriteConfigFile(snesrecomp_desktop_config_path()); return 1; }
static const char *last_error(void *ctx) { return ((StarFoxLauncherModsContext *)ctx)->error; }
static char s_arwing_rom_verdict_path[1024];
static int s_arwing_rom_verdict_ok;
static char s_arwing_rom_verdict_status[256];

static void arwing_rom_verify(const char *path) {
  if (strcmp(path, s_arwing_rom_verdict_path) == 0) return;
  mod_copy(s_arwing_rom_verdict_path, sizeof(s_arwing_rom_verdict_path), path);
  s_arwing_rom_verdict_ok = 0;
  if (!path[0]) {
    mod_copy(s_arwing_rom_verdict_status, sizeof(s_arwing_rom_verdict_status),
             "Required: select your Star Fox 64 (USA) v1.1 ROM");
    return;
  }
  Sf64Rom rom;
  const char *err = NULL;
  if (sf64_rom_load(&rom, path, &err)) {
    sf64_rom_free(&rom);
    s_arwing_rom_verdict_ok = 1;
    mod_copy(s_arwing_rom_verdict_status, sizeof(s_arwing_rom_verdict_status),
             "Verified: Star Fox 64 (USA) Rev A");
  } else {
    mod_copy(s_arwing_rom_verdict_status, sizeof(s_arwing_rom_verdict_status),
             err ? err : "Not a Star Fox 64 (USA) v1.1 ROM");
  }
}

static int feature_resource_count(void *ctx, int fi) {
  (void)ctx;
  return fi == kStarFoxModFeature_Arwing64 ? 1 : 0;
}

static int feature_resource_get(void *ctx, int fi, int index,
                                RecompLauncherCModResource *out) {
  (void)ctx;
  if (!out || index != 0 ||
      fi != kStarFoxModFeature_Arwing64)
    return 0;
  memset(out, 0, sizeof(*out));
  mod_copy(out->id, sizeof(out->id), "starfox64-us-v11");
  mod_copy(out->label, sizeof(out->label), "Star Fox 64 (USA) v1.1 ROM");
  mod_copy(out->description, sizeof(out->description),
           "Your own Star Fox 64 (USA) Rev A / v1.1 cartridge dump "
           "(.z64/.v64/.n64). Only the Arwing assets are read from it.");
  mod_copy(out->path, sizeof(out->path), g_starfox_settings.arwing64_rom_path);
  mod_copy(out->file_patterns, sizeof(out->file_patterns), "*.z64,*.v64,*.n64");
  mod_copy(out->file_description, sizeof(out->file_description),
           "Nintendo 64 ROM");
  mod_copy(out->format, sizeof(out->format), "file");
  out->required = 1;
  arwing_rom_verify(g_starfox_settings.arwing64_rom_path);
  mod_copy(out->status, sizeof(out->status), s_arwing_rom_verdict_status);
  out->verified = s_arwing_rom_verdict_ok;
  return 1;
}

static int feature_resource_set_path(void *ctx, int fi,
                                     const char *resource_id,
                                     const char *path) {
  StarFoxLauncherModsContext *mod_ctx = (StarFoxLauncherModsContext *)ctx;
  if (fi != kStarFoxModFeature_Arwing64 ||
      !resource_id || !StringEqualsNoCase(resource_id, "starfox64-us-v11") ||
      !path)
    return 0;
  if (mod_ctx) mod_ctx->error[0] = 0;
  mod_copy(g_starfox_settings.arwing64_rom_path, sizeof(g_starfox_settings.arwing64_rom_path), path);
  s_arwing_rom_verdict_path[0] = 0; /* force re-verify */
  arwing_rom_verify(g_starfox_settings.arwing64_rom_path);
  if (!s_arwing_rom_verdict_ok) {
    g_starfox_settings.arwing64_enabled = false;
    if (mod_ctx)
      mod_copy(mod_ctx->error, sizeof(mod_ctx->error),
               s_arwing_rom_verdict_status);
  }
  return 1;
}


const RecompLauncherCModProvider *StarFoxLauncherModsProvider(void) {
  static SnesSettingsMod declaration = {
    .features=features,.feature_count=7,.author="kandowontu (starfox-enhanced)",
    .source_name="starfox-enhanced",.source_url="https://github.com/kandowontu2/starfox-enhanced",
    .context=&context,.enabled=feature_enabled,.enable=enable,.read=read_option,
    .write=write_option,.save=save,.error=last_error,
    .resource_count=feature_resource_count,.resource_get=feature_resource_get,
    .resource_set_path=feature_resource_set_path
  };
  return SnesSettingsModProvider(&declaration);
}
#endif
