#include "app_types.h"
#include "net.h"
#include "config.h"
#include "cJSON.h"

void sync_selected_rom(AppState *state) {
    if (state->library.count <= 0) return;
    state->busy=true;

    cJSON   *last_save, *user_saves, *json_data = NULL;
    char  rom_save_download_url[380], rom_data_url[380], path[380];
    char *updated_at,*download_path;
    CURLcode c;
    long http_return_code = 0;
    char *response = (char *)malloc(HTTP_RESPONSE_MAX + 1);
    PlatformDef *platform = &state->catalog.platforms[state->catalog.selected];
    RomItem *rom = &state->library.roms[state->library.selected];

    // download rom data from romm api
    snprintf(path, sizeof(path),"/api/roms/%d", rom->id);
    build_api_url(rom_data_url, sizeof(rom_data_url), state, path);
    c = http_get(state, rom_data_url, response, &http_return_code);
    json_data = cJSON_ParseWithLength(response, sizeof(response));

    // get last save for the selected rom
    user_saves = cJSON_GetObjectItem(json_data, "user_saves");
    last_save = cJSON_GetArrayItem(user_saves, -1);
    updated_at = cJSON_GetStringValue(cJSON_GetObjectItem(json_data, "updated_at"));
    download_path = cJSON_GetStringValue(cJSON_GetObjectItem(json_data, "download_path"));
    build_api_url(rom_save_download_url, sizeof(rom_save_download_url), state, download_path);
    //c = http_download(state, rom_data_url, , &http_return_code);

    state->busy=true;

}
