#ifndef VITA_ROMM_SFO_PARSER_H
#define VITA_ROMM_SFO_PARSER_H

#include <stddef.h>
#define SAVE_ROOT "ux0:user/00/savedata"
#define MAX_SAVES 512

int sfo_get_string(const char *path, const char *key, char *out, size_t out_sz);
#endif
