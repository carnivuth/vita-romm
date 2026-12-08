#include "app_types.h"

void sync_selected_rom(AppState *state) {
    if (state->library.count <= 0) return;
    state->busy = true;
        char detail[240];
        snprintf(detail, sizeof(detail), "Uploading");
    state->busy = false;
        snprintf(detail, sizeof(detail), "synced");
}
