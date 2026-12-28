#pragma once
#include <cmath>
#include <cstdint>

#include "types/vec3.hpp"

// Turns a motion sensor reading into blit::tilt. No hardware here, so
// motion_logic_test.cpp checks it on the host. motion.cpp does the rest.
namespace motion_logic {
  // tilt is the direction of gravity on the screen, with length 1:
  // x to the right, y down and z into the screen. A ball rolls towards x, y.
  //
  // The sensor (U8 on the all-in-one board) sits on the front, with its x to
  // the right, y up and z towards the player. At rest it measures the push
  // against gravity, so x is the only axis that has to turn around.
  inline blit::Vec3 tilt_from_sensor(int16_t x, int16_t y, int16_t z, const blit::Vec3 &last) {
    float fx = x, fy = y, fz = z;
    float length = std::sqrt(fx * fx + fy * fy + fz * fz);

    // falling: there is no direction to report
    if(length == 0.0f)
      return last;

    return {-fx / length, fy / length, fz / length};
  }
}
