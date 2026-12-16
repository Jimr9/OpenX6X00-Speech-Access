/*
 *  SPDX-License-Identifier: LGPL-2.1-or-later
 *
 *  OpenX6X00 - what a readout says, and in what order (accessibility)
 *
 *  A readout is what the radio says for one event: a tap of the power key on the main screen, a band change. Each
 *  has its items ("Frequency", "Mode", ...); Settings > Voice chooses which of them are said and in what order, kept
 *  as the items' keys with commas between ("freq,mode,band") in a text parameter of its own
 */

#pragma once

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    READOUT_POWER,      /* the power key's tap on the main screen (screen_main.c say_screen) */
    READOUT_BAND,       /* band up and down (screen_main.c say_band) */
    READOUT_N
} readout_t;

/* The items of each readout, in their default order */
typedef enum {
    RO_POWER_FREQ, RO_POWER_MODE, RO_POWER_VFO, RO_POWER_BAND, RO_POWER_TIME, RO_POWER_BATTERY, RO_POWER_LOCK,
    RO_POWER_WIFI,
    RO_POWER_N
} readout_power_t;

typedef enum {
    RO_BAND_BAND, RO_BAND_FREQ, RO_BAND_MODE,
    RO_BAND_N
} readout_band_t;

#define READOUT_MAX 8   /* the most items a readout has */

/* How many items the readout has, an item's key in the parameter ("freq") and its name in Settings ("Frequency") */
int         readout_items(readout_t r);
const char *readout_key(readout_t r, int item);
const char *readout_label(readout_t r, int item);

/* The default order, as a parameter's text */
const char *readout_default(readout_t r);

/* The items the readout says, in order, into out (READOUT_MAX); returns how many. From the parameter */
int readout_get(readout_t r, int *out);

/* A parameter's text cleaned: known keys only, each once, in the order given ("" says nothing) */
void readout_clean(readout_t r, const char *in, char *out, size_t size);

/* The items as a parameter's text */
void readout_format(readout_t r, const int *items, int n, char *out, size_t size);

#ifdef __cplusplus
}
#endif
