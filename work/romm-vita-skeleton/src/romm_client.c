#include "romm_client.h"
#include "config.h"
#include "http_buffer.h"
#include "net.h"
#include "romm_parser.h"
#include "util.h"
#include "vita_fs.h"

void make_absolute_url(char *dst, size_t dst_size, const AppState *state, const char *maybe_path) {
    if (starts_with(maybe_path, "http://") || starts_with(maybe_path, "https://")) {
        snprintf(dst, dst_size, "%s", maybe_path);
    } else if (starts_with(maybe_path, "/")) {
        build_api_url(dst, dst_size, state, maybe_path);
    } else {
        char path[384];
        snprintf(path, sizeof(path), "/%s", maybe_path);
        build_api_url(dst, dst_size, state, path);
    }
    escape_url_spaces(dst, dst_size);
}

CURLcode romm_get_platform_roms_page_fast(AppState *state, CURL *curl, int platform_id, int limit, int offset, char *response, long *http_out) {
    char url[380];
    char path[160];
    snprintf(path, sizeof(path),
        "/api/roms?platform_ids=%d&limit=%d&offset=%d"
        "&order_by=name&order_dir=asc&with_extra=false&with_rom_id_index=false",
        platform_id, limit, offset);
    build_api_url(url, sizeof(url), state, path);
    return http_get_reuse(state, curl, url, response, http_out);
}

unsigned long long vita_now_ms(void) {
    return (unsigned long long)(sceKernelGetProcessTimeWide() / 1000ULL);
}

static bool get_rom_detail_json(AppState *state, int rom_id, char *response, long *http_out) {
    char api_path[64];
    char url[360];

    snprintf(api_path, sizeof(api_path), "/api/roms/%d", rom_id);
    build_api_url(url, sizeof(url), state, api_path);
    return http_get(state, url, response, http_out) == CURLE_OK && *http_out == 200;
}

static void log_rom_detail_failure(int rom_id, long http) {
    char detail[160];
    snprintf(detail, sizeof(detail), "rom=%d http=%ld", rom_id, http);
    log_event("rom detail failed", detail);
}

bool load_rom_metadata_from_detail(AppState *state, RomItem *rom) {
    long http = 0;
    char *response = (char *)malloc(HTTP_RESPONSE_MAX + 1);
    if (!response) return false;

    if (!get_rom_detail_json(state, rom->id, response, &http)) {
        log_rom_detail_failure(rom->id, http);
        free(response);
        return false;
    }

    long long size = parse_rom_total_size(response);
    if (size > 0) rom->size_bytes = size;

    if (find_cover_url(response, response + strlen(response), rom->cover_url, sizeof(rom->cover_url))) {
        char detail[320];
        snprintf(detail, sizeof(detail), "rom=%d size=%lld url=%.210s",
            rom->id, rom->size_bytes, rom->cover_url);
        log_event("rom detail loaded", detail);
        free(response);
        return true;
    }

    char detail[180];
    snprintf(detail, sizeof(detail), "rom=%d size=%lld name=%.90s", rom->id, rom->size_bytes, rom->name);
    log_event("rom cover missing", detail);
    free(response);
    return size > 0;
}

int load_rom_file_list(AppState *state, const RomItem *rom, RomFileItem *files, int max_files) {
    long http = 0;

    if (!get_rom_detail_json(state, rom->id, http_response, &http)) {
        char detail[160];
        snprintf(detail, sizeof(detail), "rom=%d http=%ld", rom->id, http);
        log_event("rom files failed", detail);
        return 0;
    }
    return parse_rom_files(http_response, files, max_files);
}
