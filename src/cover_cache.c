#include "cover_cache.h"
#include "curl/curl.h"
#include "net.h"
#include "vita_fs.h"


static bool file_has_content(const char *path) {
    SceIoStat st;
    return sceIoGetstat(path, &st) >= 0 && st.st_size > 0;
}

void load_and_cache_icon(AppState *state, char* icon_url, char* icon_path, vita2d_texture** icon) {
    long http = 0;

    if (!usable_file_exists(icon_path)) {
        snprintf(state->status, sizeof(state->status), "Loading icon");
        log_event("downloading icon",icon_url );
        CURLcode c = http_download(state, icon_url, icon_path, &http);
        if (c != CURLE_OK || http != 200) {
            sceIoRemove(icon_path);
        }
    }
    log_event("loading icon png",icon_path );
    *icon = vita2d_load_PNG_file(icon_path);
    if (!*icon){
      log_event("loading icon jpeg",icon_path );
      *icon = vita2d_load_JPEG_file(icon_path);
    }
}

