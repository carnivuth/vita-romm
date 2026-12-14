#include "platforms.h"
#include "app_types.h"
#include "cJSON.h"
#include "cover_cache.h"
#include "saves/saves.h"


static void mark_known_platform(PlatformDef *p, SupportLevel support, PlatformIconIndex icon) {
  p->support_level = support;
  p->icon_index = icon;
  p->known = true;
}

void parse_platform_from_json(AppState *state, cJSON *json, PlatformDef *platform){

  int slug_size = strlen(cJSON_GetStringValue(cJSON_GetObjectItem(json, "slug"))) + 1;
  int label_size = strlen(cJSON_GetStringValue(cJSON_GetObjectItem(json, "display_name"))) + 1;
  platform->slug = malloc(slug_size);
  platform->label = malloc(label_size);

  snprintf(platform->slug, slug_size, "%s", cJSON_GetStringValue(cJSON_GetObjectItem(json, "slug")));
  snprintf(platform->label, label_size, "%s", cJSON_GetStringValue(cJSON_GetObjectItem(json, "display_name")));

  platform->id = cJSON_GetNumberValue(cJSON_GetObjectItem(json, "id"));
  platform->rom_count = cJSON_GetNumberValue(cJSON_GetObjectItem(json, "rom_count"));

  if (strcmp(platform->slug,"psvita") == 0) {
    snprintf(platform->path, sizeof(platform->path), "%s", state->vita_download_dir);
    platform->install_mode = INSTALL_VITA;
    platform->save_count = get_save_list(platform->saves, MAX_SAVES, PSVITA_SAVE_ROOT);
    platform->has_saves = platform->save_count > 0;

    mark_known_platform(platform, SUPPORT_MANAGED, ICON_PSVITA); platform->path_configured = true;

  }else if (strcmp(platform->slug,"psp") == 0) {
    snprintf(platform->path, sizeof(platform->path), "%s", state->psp_install_dir);
    platform->install_mode = INSTALL_ADRENALINE_PSP;
    mark_known_platform(platform, SUPPORT_MANAGED, ICON_PSP);
    platform->path_configured = true;
    platform->save_count = get_save_list(platform->saves, MAX_SAVES, PSP_SAVE_ROOT);
    platform->has_saves = platform->save_count > 0;

  }else if (strcmp(platform->slug,"psx") == 0) {
    platform->install_mode = INSTALL_PSX;
    mark_known_platform(platform, SUPPORT_VERIFIED, ICON_PSX);

  } else if (strcmp(platform->slug, "gba") == 0) {
    mark_known_platform(platform, SUPPORT_VERIFIED, ICON_GBA);

  } else if (strcmp(platform->slug, "gb") == 0) {
    mark_known_platform(platform, SUPPORT_VERIFIED, ICON_GB);

  } else if (strcmp(platform->slug, "gbc") == 0) {
    mark_known_platform(platform, SUPPORT_VERIFIED, ICON_GBC);

  } else if (strcmp(platform->slug, "nes") == 0) {
    mark_known_platform(platform, SUPPORT_VERIFIED, ICON_NES);

  } else if (strcmp(platform->slug, "snes") == 0) {
    mark_known_platform(platform, SUPPORT_VERIFIED, ICON_SNES);

  } else if (strcmp(platform->slug, "genesis") == 0) {
    mark_known_platform(platform, SUPPORT_VERIFIED, ICON_GENESIS);

  } else if (strcmp(platform->slug, "n64") == 0) {
    mark_known_platform(platform, SUPPORT_UNTESTED, ICON_N64);
  }else{
    platform->support_level = SUPPORT_UNTESTED;
    platform->known = false;
    platform->icon_index = ICON_FALLBACK;
  }


  snprintf(platform->icon_path, sizeof(platform->icon_path), "%s/%s.%s", PLATFORM_ICON_CACHE_DIR, platform->slug, ".svg");
  snprintf(platform->icon_url, sizeof(platform->icon_url), "%s/assets/platforms/%s.%s", state->server_url,platform->slug, ".svg");
  load_and_cache_icon(state,platform->icon_url,platform->icon_path,&(platform->icon));

}

