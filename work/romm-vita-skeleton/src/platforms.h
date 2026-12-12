#ifndef VITA_ROMM_PLATFORMS_H
#define VITA_ROMM_PLATFORMS_H

#include "app_types.h"
#include "cJSON.h"

void parse_platform_from_json(AppState *state, cJSON *json, PlatformDef *platform);
#endif
