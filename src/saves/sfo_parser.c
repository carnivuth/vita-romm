#include <psp2/io/dirent.h>
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "sfo_parser.h"


// Minimal PARAM.SFO string lookup
// SFO is a file composed by lines in this format
// KEY (2 bytes) | DATA
int sfo_get_string(const char *path, const char *key, char *out, size_t out_sz) {
    static uint8_t buf[16 * 1024];

    SceUID fd = sceIoOpen(path, SCE_O_RDONLY, 0);
    if (fd < 0) return -1;
    int size = sceIoRead(fd, buf, sizeof(buf));
    sceIoClose(fd);
    if (size < 20) return -1;

    uint32_t magic, key_off, data_off, count;
    memcpy(&magic,    buf + 0,  4);
    memcpy(&key_off,  buf + 8,  4);
    memcpy(&data_off, buf + 12, 4);
    memcpy(&count,    buf + 16, 4);
    if (magic != 0x46535000) return -1;  // "\0PSF"

    for (uint32_t i = 0; i < count; i++) {
        uint8_t *e = buf + 20 + i * 16;
        uint16_t k_off;
        uint32_t d_off;
        memcpy(&k_off, e + 0, 2);
        memcpy(&d_off, e + 12, 4);

        if (key_off + k_off >= (uint32_t)size || data_off + d_off >= (uint32_t)size)
            continue;

        if (strcmp((const char *)buf + key_off + k_off, key) == 0) {
            strncpy(out, (const char *)buf + data_off + d_off, out_sz - 1);
            out[out_sz - 1] = '\0';
            // PARAM.SFO titles can contain newlines; flatten them
            for (char *p = out; *p; p++) if (*p == '\n') *p = ' ';
            return 0;
        }
    }
    return -1;
}
