#include "motion_logic.hpp"

#include <cmath>
#include <cstdio>

// Host-only check of the tilt directions. Not part of BlitHalPico.
//   g++ -std=c++17 -I../32blit -o /tmp/motion_logic_test motion_logic_test.cpp && /tmp/motion_logic_test
using motion_logic::tilt_from_sensor;
using blit::Vec3;

static int failures = 0;

static void check(const Vec3 &tilt, float x, float y, float z, const char *what) {
  if(std::fabs(tilt.x - x) > 0.01f || std::fabs(tilt.y - y) > 0.01f || std::fabs(tilt.z - z) > 0.01f) {
    std::fprintf(stderr, "FAIL: %s: %.2f, %.2f, %.2f\n", what, tilt.x, tilt.y, tilt.z);
    failures++;
  }
}

int main() {
  // +/-2 g range: 1 g reads about 16384. The sensor measures the push that
  // holds the console up, so the side that faces up reads +1 g.
  constexpr int16_t g = 16384;
  const Vec3 last(0, 0, 1);

  check(tilt_from_sensor(0, 0, g, last), 0, 0, 1, "flat on a table, screen up");
  check(tilt_from_sensor(0, 0, -g, last), 0, 0, -1, "screen down");
  check(tilt_from_sensor(-g, 0, 0, last), 1, 0, 0, "right edge down");
  check(tilt_from_sensor(g, 0, 0, last), -1, 0, 0, "left edge down");
  check(tilt_from_sensor(0, g, 0, last), 0, 1, 0, "upright, bottom edge down");
  check(tilt_from_sensor(0, -g, 0, last), 0, -1, 0, "top edge down");

  // 30 degrees to the right
  check(tilt_from_sensor(-g / 2, 0, 14189, last), 0.5f, 0, 0.866f, "30 degrees right");

  // always length 1, also when shaken past the range
  check(tilt_from_sensor(-32768, -32768, -32768, last), 0.577f, -0.577f, -0.577f, "full scale");
  check(tilt_from_sensor(0, 0, g / 2, last), 0, 0, 1, "half a g");

  // falling: no direction, so the last one stays
  check(tilt_from_sensor(0, 0, 0, Vec3(1, 0, 0)), 1, 0, 0, "no reading keeps the last tilt");

  if(failures)
    std::fprintf(stderr, "%i failure(s)\n", failures);
  else
    std::printf("motion_logic: all checks passed\n");

  return failures ? 1 : 0;
}
