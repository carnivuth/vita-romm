#include "roms.h"
#include "vita_fs.h"
#include "cover_cache.h"
#include "app_types.h"
#include "cJSON.h"

void parse_rom_from_json(AppState *state, cJSON *json, RomItem *rom){

  rom->id = cJSON_GetNumberValue(cJSON_GetObjectItem(json, "id"));

  rom->name = malloc(strlen(cJSON_GetStringValue(cJSON_GetObjectItem(json, "name"))) + 1);
  rom->file_name = malloc(strlen(cJSON_GetStringValue(cJSON_GetObjectItem(json, "fs_name"))) + 1);
  rom->cover_url = malloc(strlen(cJSON_GetStringValue(cJSON_GetObjectItem(json, "url_cover"))) + 1);

  snprintf(rom->name, sizeof(rom->name), "%s", cJSON_GetStringValue(cJSON_GetObjectItem(json, "name")));
  snprintf(rom->file_name, sizeof(rom->file_name), "%s", cJSON_GetStringValue(cJSON_GetObjectItem(json, "fs_name")));
  snprintf(rom->cover_url, sizeof(rom->cover_url), "%s", cJSON_GetStringValue(cJSON_GetObjectItem(json, "url_cover")));
  snprintf(rom->cover_path, sizeof(rom->cover_path), "%s/%s_%d.png", POSTER_CACHE_DIR, cJSON_GetStringValue(cJSON_GetObjectItem(json, "platform_slug")), rom->id);

  rom->size_bytes = cJSON_GetNumberValue(cJSON_GetObjectItem(json, "fs_size_bytes"));
  rom->is_downloaded = false;
  rom->is_installed = false;
  rom->is_synced = false;

  load_and_cache_icon(state, rom->cover_url, rom->cover_path, &(rom->cover));
}

void free_rom(RomItem *rom){

  if(rom->name != NULL){
    free(rom->name);
    rom->name = NULL;
  }
  if(rom->cover_url != NULL){
    free(rom->cover_url);
    rom->cover_url = NULL;
  }
  if(rom->file_name != NULL){
    free(rom->file_name);
    rom->file_name = NULL;
  }
  if(rom->cover != NULL){
    vita2d_free_texture(rom->cover);
    rom->cover = NULL;
  }

}

