#ifndef SUNSET_PS3_PAD_H
#define SUNSET_PS3_PAD_H

#include "../../input/game_input.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Thin PSL1GHT/libpad adapter. Compile only for the PS3 target. */
typedef struct {
    int initialized;
    unsigned int port;
    GameInput cached_input;
} Ps3Pad;

int ps3_pad_init(Ps3Pad *pad, unsigned int port);
int ps3_pad_poll(Ps3Pad *pad, GameInput *out);
void ps3_pad_shutdown(Ps3Pad *pad);

#ifdef __cplusplus
}
#endif
#endif
