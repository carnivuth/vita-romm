#include <psp2/io/stat.h>
#include <psp2/io/dirent.h>
#include <stdio.h>
#include <string.h>
#include <psp2/rtc.h>   // SceDateTime
#include "saves.h"
#include "sfo_parser.h"
#include "../app_types.h"


int get_save_list(SaveEntry *list, int max,char * save_root) {
    SceUID dfd = sceIoDopen(SAVE_ROOT);
    if (dfd < 0) return dfd;

    int n = 0;
    SceIoDirent d;
    int res;
    do {
        memset(&d, 0, sizeof(d));
        res = sceIoDread(dfd, &d);
        if (res > 0 && SCE_S_ISDIR(d.d_stat.st_mode) && n < max) {
            SaveEntry *e = &list[n];
            memset(e, 0, sizeof(*e));
            strncpy(e->title_id, d.d_name, sizeof(e->title_id) - 1);

            char save_sfo[256];
            snprintf(save_sfo, sizeof(save_sfo), save_root ,"/%s/sce_sys/param.sfo", e->title_id);

            // parse title from param.sfo
            if ( sfo_get_string(save_sfo, "TITLE", e->title, sizeof(e->title)) < 0) {
                strncpy(e->title, e->title_id, sizeof(e->title) - 1);
            }

            // mtime of the save's param.sfo
            SceIoStat st;
            memset(&st, 0, sizeof(st));
            if (sceIoGetstat(save_sfo, &st) >= 0) {
                e->mtime = st.st_mtime;
                e->has_mtime = 1;
            }
            n++;
        }
    } while (res > 0);

    sceIoDclose(dfd);
    return n;
}

int search_save_by_title(SaveEntry *list, int count, RomItem *rom) {
    for (int i = 0; i < count; i++) {
        if (
            strcmp(list[i].title, rom->name) == 0 ||
            strstr(list[i].title, rom->name) != NULL ||
            strstr(rom->name, list[i].title) != NULL
          ){

          rom->has_save = true;
          rom->save=list[i];
        }
    }
    return -1;
}
