#ifndef VITA_ROMM_COVER_CACHE_H
#define VITA_ROMM_COVER_CACHE_H

#include "app_types.h"

void load_and_cache_icon(AppState *state, char* icon_url, char* icon_path, vita2d_texture** icon);

#endif
