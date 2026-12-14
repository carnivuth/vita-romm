#ifndef VITA_ROMM_ROMS_H
#define VITA_ROMM_ROMS_H

#include "app_types.h"
#include "cJSON.h"

void parse_rom_from_json(AppState *state, cJSON *json, RomItem *rom,PlatformDef *p);
void free_rom(RomItem *rom);

#endif
