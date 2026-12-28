#include "motion.hpp"
#include "config.h"

#ifdef UTILITY_MODULE_I2C

#include "hardware/i2c.h"

#include "engine/api_private.hpp"
#include "engine/system.hpp"

#include "modules.hpp"
#include "motion_logic.hpp"

static constexpr uint8_t address = 0x6A;
static constexpr uint32_t i2c_timeout_us = 2000;
static constexpr uint32_t read_interval_ms = 10;

enum Reg : uint8_t {
  CTRL1_XL  = 0x10,
  CTRL3_C   = 0x12,
  CTRL6_C   = 0x15,
  OUTX_L_XL = 0x28,
};

static bool running = false;
static uint32_t last_read = 0;

static bool write_reg(Reg reg, uint8_t value) {
  uint8_t data[]{reg, value};
  return i2c_write_timeout_us(i2c_default, address, data, 2, false, i2c_timeout_us) == 2;
}

void init_motion() {
  if(!(get_hardware_flags() & blit::HW_MOTION))
    return;

  // The gyroscope stays off, only the accelerometer runs (about 0.1 mA).
  running = write_reg(CTRL3_C, 0x74)   // whole readings only (BDU), several registers per read,
                                       // interrupt pin open drain and active low: it shares a pull-up
         && write_reg(CTRL6_C, 0x10)   // no high-performance mode, to save power
         && write_reg(CTRL1_XL, 0x40); // 104 readings a second, +/-2 g
}

void update_motion(uint32_t time) {
  if(!running || time - last_read < read_interval_ms)
    return;
  last_read = time;

  uint8_t reg = OUTX_L_XL;
  uint8_t data[6];
  if(i2c_write_timeout_us(i2c_default, address, &reg, 1, true, i2c_timeout_us) != 1
     || i2c_read_timeout_us(i2c_default, address, data, 6, false, i2c_timeout_us) != 6)
    return; // keep the last tilt

  auto axis = [&data](int i) { return int16_t(data[i * 2] | data[i * 2 + 1] << 8); };
  auto &tilt = blit::api_data.tilt;
  tilt = motion_logic::tilt_from_sensor(axis(0), axis(1), axis(2), tilt);
}

void motion_off() {
  if(running)
    write_reg(CTRL1_XL, 0);
  running = false;
}

#else

void init_motion() {}
void update_motion(uint32_t) {}
void motion_off() {}

#endif
