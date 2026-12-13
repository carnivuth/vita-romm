#include "roms.h"
#include "vita_fs.h"
#include "cover_cache.h"
#include "app_types.h"
#include "cJSON.h"

void parse_rom_from_json(AppState *state, cJSON *json, RomItem *rom){

  rom->id = cJSON_GetNumberValue(cJSON_GetObjectItem(json, "id"));
  rom->name = cJSON_GetStringValue(cJSON_GetObjectItem(json, "name"));
  rom->file_name = cJSON_GetStringValue(cJSON_GetObjectItem(json, "fs_name"));
  rom->cover_url = cJSON_GetStringValue(cJSON_GetObjectItem(json, "url_cover"));
  snprintf(rom->cover_path, sizeof(rom->cover_path), "%s/%s_%d.png", POSTER_CACHE_DIR, cJSON_GetStringValue(cJSON_GetObjectItem(json, "platform_slug")), rom->id);
  rom->size_bytes = cJSON_GetNumberValue(cJSON_GetObjectItem(json, "fs_size_bytes"));
  rom->is_downloaded = false;
  rom->is_installed = false;
  rom->is_synced = false;

  // check if rom has values, unload them to avoid strange behaviour
  if (rom->cover != NULL) {
    //vita2d_free_texture(rom->cover);
    //rom->cover = NULL;
  }

  load_and_cache_icon(state, rom->cover_url, rom->cover_path, &(rom->cover));
  if(!rom->cover) log_event("error","asdrubale");
}

