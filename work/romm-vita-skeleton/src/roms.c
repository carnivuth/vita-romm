#include "roms.h"
#include "saves/saves.h"
#include "vita_fs.h"
#include "cover_cache.h"
#include "app_types.h"
#include "cJSON.h"

void parse_rom_from_json(AppState *state, cJSON *json, RomItem *rom,PlatformDef *p){

  rom->id = cJSON_GetNumberValue(cJSON_GetObjectItem(json, "id"));

  int name_size = strlen(cJSON_GetStringValue(cJSON_GetObjectItem(json, "name"))) + 1;
  int file_name_size = strlen(cJSON_GetStringValue(cJSON_GetObjectItem(json, "fs_name"))) + 1;
  int cover_url_size = strlen(cJSON_GetStringValue(cJSON_GetObjectItem(json, "url_cover"))) + 1;


  rom->name = malloc(name_size);
  rom->file_name = malloc(file_name_size);
  rom->cover_url = malloc(cover_url_size);

  snprintf(rom->name, name_size, "%s", cJSON_GetStringValue(cJSON_GetObjectItem(json, "name")));
  snprintf(rom->file_name, file_name_size, "%s", cJSON_GetStringValue(cJSON_GetObjectItem(json, "fs_name")));
  snprintf(rom->cover_url, cover_url_size, "%s", cJSON_GetStringValue(cJSON_GetObjectItem(json, "url_cover")));
  snprintf(rom->cover_path, sizeof(rom->cover_path), "%s/%s_%d.png", POSTER_CACHE_DIR, cJSON_GetStringValue(cJSON_GetObjectItem(json, "platform_slug")), rom->id);

  rom->size_bytes = cJSON_GetNumberValue(cJSON_GetObjectItem(json, "fs_size_bytes"));
  rom->is_downloaded = false;
  rom->is_installed = false;
  rom->is_synced = false;

  load_and_cache_icon(state, rom->cover_url, rom->cover_path, &(rom->cover));
  if (p->has_saves){
    search_save_by_title(p->saves, p->save_count, rom);
  }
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

