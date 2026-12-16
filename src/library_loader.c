#include "library_loader.h"
#include "cJSON.h"
#include "config.h"
#include "net.h"
#include "curl/curl.h"
#include "platforms.h"
#include "roms.h"
#include "vita_fs.h"

void load_platforms(AppState *state) {
    state->busy = true;
    snprintf(state->status, sizeof(state->status), "Loading platforms");
    snprintf(state->detail, sizeof(state->detail), "GET /api/platforms");

    char url[360];
    long http_code = 0;
    cJSON   *json_response = NULL;
    char *http_response = (char *)malloc(HTTP_RESPONSE_MAX + 1);

    // make api call to romm server to get platforms
    build_api_url(url, sizeof(url), state, "/api/platforms");
    CURLcode c = http_get(state, url, http_response, &http_code);
    if (c != CURLE_OK || http_code != 200) {
        snprintf(state->status, sizeof(state->status), "RomM API error");
        snprintf(state->detail, sizeof(state->detail), "platforms: %s / %ld", curl_easy_strerror(c), http_code);
        state->busy = false;
        return;
    }
    log_event("http_response", http_response);

    // parse the json response, loop the json array and add elements to the state.catalog.platform array
    json_response = cJSON_Parse(http_response);
    free(http_response);
    char * log = cJSON_PrintUnformatted(json_response);
    log_event("json_response", log);
    free(log);

    cJSON *json_platform = NULL;
    int platform_index =0;
    cJSON_ArrayForEach(json_platform,json_response){
      char * log = cJSON_PrintUnformatted(json_platform);
      log_event("parsing platform:", log);
      free(log);
      parse_platform_from_json(state,json_platform,&(state->catalog.platforms[platform_index]));
      platform_index++;
    }
    free(json_response);

    state->catalog.count = platform_index;
    state->catalog.selected = 0;
    if (state->catalog.count <= 0) {
        snprintf(state->status, sizeof(state->status), "No platforms");
        snprintf(state->detail, sizeof(state->detail), "RomM returned no platforms");
        state->busy = false;
        return;
    }

    char detail[160];
    snprintf(detail, sizeof(detail), "count=%d", state->catalog.count);
    log_event("platforms loaded", detail);

    snprintf(state->status, sizeof(state->status), "Ready");
    snprintf(state->detail, sizeof(state->detail), "Choose platform");
    state->view = VIEW_PLATFORMS;
    state->busy = false;
}


void load_games(AppState *state, int platform_index) {
    if (platform_index < 0 || platform_index >= state->catalog.count) return;
    PlatformDef *p = &state->catalog.platforms[platform_index];
    if (p->id < 0) {
        snprintf(state->status, sizeof(state->status), "%s not found", p->label);
        return;
    }

    state->busy = true;
    snprintf(state->status, sizeof(state->status), "Loading platform %s", p->slug);
    snprintf(state->detail, sizeof(state->detail), "GET /api/roms");

    long http_code = 0;
    cJSON   *json_response = NULL;
    char *http_response = (char *)malloc(HTTP_RESPONSE_MAX + 1);
    int url_size = strlen(state->server_url) + strlen("/api/roms?platform_ids=") + sizeof(int) + 1;
    char * url = malloc(url_size);
    url[0]= '\0';

    snprintf(url, url_size, "%s/api/roms?platform_ids=%d",state->server_url , p->id);

    // make api call to romm server to get platforms
    CURLcode c = http_get(state, url, http_response, &http_code);
    if (c != CURLE_OK || http_code != 200) {
        snprintf(state->status, sizeof(state->status), "RomM API error");
        snprintf(state->detail, sizeof(state->detail), "platforms: %s / %ld", curl_easy_strerror(c), http_code);
        state->busy = false;
        free(http_response);
        free(url);

        return;
    }
    log_event("http_response", http_response);

    // parse the json response, loop the json array and add elements to the state.catalog.platform.roms array
    json_response = cJSON_Parse(http_response);
    free(http_response);
    char * log = cJSON_PrintUnformatted(json_response);
    log_event("json_response", log);
    free(log);
    cJSON *json_roms = cJSON_GetObjectItem(json_response, "items");

    // Free any existing data in the roms array before parsing new data
    for(int i=0; i<state->library.count; i++){
      free_rom(&(state->library.roms[i]));
    }

    cJSON *json_rom = NULL;
    int rom_index =0;

    cJSON_ArrayForEach(json_rom,json_roms){
      char * log = cJSON_PrintUnformatted(json_rom);
      log_event("parsing platform:", log);
      free(log);
      parse_rom_from_json(state,json_rom,&(state->library.roms[rom_index]),p);
      rom_index++;
    }

    cJSON_Delete(json_response);
    state->library.count = rom_index;
    state->library.selected = 0;

    state->view = VIEW_GAMES;
    state->busy = false;

}

void lock_games(AppState *state) {
    if (state->library_worker.lock >= 0) sceKernelWaitSema(state->library_worker.lock, 1, NULL);
}

void unlock_games(AppState *state) {
    if (state->library_worker.lock >= 0) sceKernelSignalSema(state->library_worker.lock, 1);
}
