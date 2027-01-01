#include "ps3_pad.h"

#include <string.h>
#include <io/pad.h>

#define PS3_STICK_DEADZONE 0.12f

static float clampf(float value, float low, float high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

static float normalize_stick(unsigned int raw) {
    float value = ((float)raw - 128.0f) / 127.0f;
    value = clampf(value, -1.0f, 1.0f);
    if (value > -PS3_STICK_DEADZONE && value < PS3_STICK_DEADZONE)
        return 0.0f;
    if (value > 0.0f)
        return (value - PS3_STICK_DEADZONE) / (1.0f - PS3_STICK_DEADZONE);
    return (value + PS3_STICK_DEADZONE) / (1.0f - PS3_STICK_DEADZONE);
}

static float trigger_value(unsigned int pressure, unsigned int digital) {
    float value = (float)pressure / 255.0f;
    if (value <= 0.0f && digital) value = 1.0f;
    return clampf(value, 0.0f, 1.0f);
}

int ps3_pad_init(Ps3Pad *pad, unsigned int port) {
    if (!pad || port >= MAX_PORT_NUM) return -1;

    memset(pad, 0, sizeof(*pad));
    if (ioPadInit(MAX_PORT_NUM) != 0) return -2;

    pad->port = port;
    pad->initialized = 1;
    game_input_clear(&pad->cached_input);
    return 0;
}

int ps3_pad_poll(Ps3Pad *pad, GameInput *out) {
    padInfo info;
    padData data;

    if (!pad || !out || !pad->initialized) return -1;

    memset(&info, 0, sizeof(info));
    if (ioPadGetInfo(&info) != 0) return -2;
    if (pad->port >= MAX_PADS || !info.status[pad->port]) {
        game_input_clear(&pad->cached_input);
        *out = pad->cached_input;
        return 0;
    }

    memset(&data, 0, sizeof(data));
    if (ioPadGetData(pad->port, &data) != 0) return -3;

    /* PSL1GHT documents len==0 as no new input. Keep the last complete
       sample rather than interpreting an unchanged frame as released. */
    if (data.len > 0) {
        pad->cached_input.steer_axis = normalize_stick(data.ANA_L_H);
        pad->cached_input.throttle_axis =
            trigger_value(data.PRE_R2, data.BTN_R2);
        pad->cached_input.brake_axis =
            trigger_value(data.PRE_L2, data.BTN_L2);
        pad->cached_input.handbrake_pressed = data.BTN_CROSS ? 1 : 0;
        pad->cached_input.pause_pressed = data.BTN_START ? 1 : 0;
        pad->cached_input.camera_pressed = data.BTN_TRIANGLE ? 1 : 0;
        game_input_clamp(&pad->cached_input);
    }

    *out = pad->cached_input;
    return 1;
}

void ps3_pad_shutdown(Ps3Pad *pad) {
    if (!pad || !pad->initialized) return;
    ioPadEnd();
    pad->initialized = 0;
    game_input_clear(&pad->cached_input);
}
