#include "../app_types.h"
#include "../net.h"
#include "../vita_fs.h"
#include "../config.h"
#include "../cJSON.h"
#include <psp2/net/net.h>

void register_device(AppState *state ) {

    // make api call to romm server to register device
    char url[360];
    long http_code = 0;
    cJSON   *json_response = NULL;
    char *http_response = (char *)malloc(HTTP_RESPONSE_MAX + 1);
    build_api_url(url, sizeof(url), state, "/api/devices");

    cJSON * json_body = cJSON_CreateObject();
    cJSON_AddStringToObject(json_body, "name", "PlayStation Vita");
    cJSON_AddStringToObject(json_body, "platform", "sony Playstation Vita");
    cJSON_AddStringToObject(json_body, "client", APP_TITLE);
    cJSON_AddStringToObject(json_body, "client_version", ROMM_VITA_VERSION);
    cJSON_AddStringToObject(json_body, "hostname", state->hostname);
    cJSON_AddStringToObject(json_body, "mac_address", state->mac_address);
    cJSON_AddStringToObject(json_body, "sync_mode", "api");
    char* json_body_string = cJSON_Print(json_body);

    log_event("device registration json body",json_body_string);
    CURLcode c = http_post(state, url,json_body_string, http_response, &http_code);
    if (c != CURLE_OK || (http_code != 200 && http_code != 201)) {
        snprintf(state->status, sizeof(state->status), "RomM API error");
        snprintf(state->detail, sizeof(state->detail), "register device: %s / %ld", curl_easy_strerror(c), http_code);
        log_event("device registration failed",curl_easy_strerror(c));
        state->busy = false;
        cJSON_Delete(json_body);
        free(http_response);
        free(json_body_string);
        return;
    }
    cJSON_Delete(json_response);
    free(json_body_string);
    log_event("http_response", http_response);

    // parse the json response
    json_response = cJSON_Parse(http_response);
    free(http_response);
    log_event("json_response", cJSON_Print(json_response));

    // get device_id from response to start the negotiation protocol https://docs.romm.app/latest/developers/device-sync-protocol/
    state->device_id = cJSON_GetStringValue(cJSON_GetObjectItem(json_response, "device_id"));

}

void negotiate_sync(AppState * state, RomItem rom){
  // prepare save data for server upload, this should be platform specific based on the savefile layout (directory/single file)
  // important parameter is the updated_at that it's used from the server to understand if the local file is newer
  return;
}

void sync_rom(AppState *state,RomItem rom) {
    if (state->library.count <= 0) return;
    state->busy=true;
    register_device(state);
    negotiate_sync(state,rom);
    state->busy=false;

}
