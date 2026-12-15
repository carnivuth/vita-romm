#ifndef VITA_ROMM_SAVES_H
#define VITA_ROMM_SAVES_H

#include "../app_types.h"


int get_save_list(SaveEntry *list, int max,char * save_root);
int search_save_by_title(SaveEntry *list, int count, RomItem *rom);
#endif
