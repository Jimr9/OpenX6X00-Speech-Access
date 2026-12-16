/*
 *  SPDX-License-Identifier: LGPL-2.1-or-later
 *
 *  OpenX6X00 - what a readout says, and in what order (accessibility)
 */

#include "voice_readouts.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "cfg/cfg_api.h"

typedef struct {
    const char *key;
    const char *label;
} readout_item_t;

static const readout_item_t power_items[RO_POWER_N] = {
    [RO_POWER_FREQ]    = {"freq", "Frequency"},
    [RO_POWER_MODE]    = {"mode", "Mode"},
    [RO_POWER_VFO]     = {"vfo", "VFO or split"},
    [RO_POWER_BAND]    = {"band", "Band"},
    [RO_POWER_TIME]    = {"time", "Time"},
    [RO_POWER_BATTERY] = {"battery", "Battery"},
    [RO_POWER_LOCK]    = {"lock", "Dial locked"},
    [RO_POWER_WIFI]    = {"wifi", "WiFi address"},
};

static const readout_item_t band_items[RO_BAND_N] = {
    [RO_BAND_BAND] = {"band", "Band"},
    [RO_BAND_FREQ] = {"freq", "Frequency"},
    [RO_BAND_MODE] = {"mode", "Mode"},
};

static const struct {
    const readout_item_t *items;
    int                   n;
    const char           *def;
} readouts[READOUT_N] = {
    [READOUT_POWER] = {power_items, RO_POWER_N, "freq,mode,vfo,band,time,battery,lock,wifi"},
    [READOUT_BAND]  = {band_items, RO_BAND_N, "band,freq,mode"},
};

int readout_items(readout_t r) {
    return readouts[r].n;
}

const char *readout_key(readout_t r, int item) {
    return readouts[r].items[item].key;
}

const char *readout_label(readout_t r, int item) {
    return readouts[r].items[item].label;
}

const char *readout_default(readout_t r) {
    return readouts[r].def;
}

/* The items named in text, known ones only, each once */
static int parse(readout_t r, const char *text, int *out) {
    int         n = 0;
    const char *p = text;

    while (*p && n < READOUT_MAX) {
        const char *end = strchr(p, ',');
        size_t      len = end ? (size_t)(end - p) : strlen(p);

        for (int i = 0; i < readouts[r].n; i++) {
            const char *key = readouts[r].items[i].key;
            bool        dup = false;

            if (strlen(key) != len || strncmp(p, key, len) != 0) continue;
            for (int k = 0; k < n; k++) dup = dup || out[k] == i;
            if (!dup) out[n++] = i;
            break;
        }
        if (!end) break;
        p = end + 1;
    }
    return n;
}

int readout_get(readout_t r, int *out) {
    ParamText *p = r == READOUT_POWER ? cfg_voice_read_power : cfg_voice_read_band;
    char       text[128];

    if (!p) return parse(r, readouts[r].def, out);
    param_t_get(p, text, sizeof(text));
    return parse(r, text, out);
}

void readout_format(readout_t r, const int *items, int n, char *out, size_t size) {
    size_t o = 0;

    if (size) out[0] = '\0';
    for (int k = 0; k < n; k++) {
        int w = snprintf(out + o, size - o, "%s%s", k ? "," : "", readouts[r].items[items[k]].key);

        if (w < 0 || (size_t)w >= size - o) break;
        o += (size_t)w;
    }
}

void readout_clean(readout_t r, const char *in, char *out, size_t size) {
    int items[READOUT_MAX];

    readout_format(r, items, parse(r, in, items), out, size);
}
