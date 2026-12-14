#ifndef VITA_ROMM_SAVES_H
#define VITA_ROMM_SAVES_H

#define PSVITA_SAVE_ROOT "ux0:user/00/savedata"
#define PSP_SAVE_ROOT "ux0:pspemu/PSP/SAVEDATA"
#define MAX_SAVES 512

typedef struct {
    char title_id[16];
    char title[128];
    SceDateTime mtime;   // last modified time of the save's param.sfo
    int has_mtime;       // 0 if the stat failed
} SaveEntry;

int get_save_list(SaveEntry *list, int max,char * save_root);
#endif
