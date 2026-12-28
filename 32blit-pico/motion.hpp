#pragma once
#include <cstdint>

// The motion sensor (LSM6DS3TR-C), read into blit::tilt.
// Call after init_modules().
void init_motion();
void update_motion(uint32_t time);

// Stops the sensor before the console sleeps. It has no reset line, so it
// would keep measuring otherwise.
void motion_off();
