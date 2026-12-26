# Display driver

The console uses a 128×128 SSD1351 colour OLED over SPI. The board selects the `dbi_ssd1351` driver in `32blit-pico/board/chilichip_vgc/config.cmake`, and the pins are set in `config.h`:

| Signal | GPIO, board v3.0.0 | GPIO, v1.1.4 |
| ------ | ------------------ | ------------ |
| `LCD_SCK_PIN` | 26 | 18 |
| `LCD_MOSI_PIN` | 27 | 19 |
| `LCD_CS_PIN` | 28 | 17 |
| `LCD_DC_PIN` | 22 | 21 |
| `LCD_RESET_PIN` | 21 | 20 |
| SPI clock cap | 20 MHz (`LCD_MAX_CLOCK`) | |
| Rotation | 2 (180°, `LCD_ROTATION`) | |

The data goes out through PIO0, not the SPI block, so any pins work.

The TFT version (`chilichip_vgc_tft`) uses the `dbi_st7735s` driver on the same pins, at 15 MHz. Its backlight follows the reset line, so it has no brightness control. Its rotation is not checked on a real panel yet.

## Timing

A 128×128 RGB565 frame is 32 768 bytes, which takes about **13.1 ms** to send at 20 MHz. The transfer runs by DMA, so the CPU is free to work on the next frame meanwhile. That leaves room for well over 30 frames a second.

Phone cameras at 30 or 60 fps can still beat against the OLED's own PWM refresh. Rolling bands on a camera are the shutter, not tearing in the picture.

## Tuning

| Item | Setting |
| ---- | ------- |
| `0xB3` clock divider | `0xF0`: maximum oscillator, ÷1, about twice the OLED's PWM refresh of the old `0xF1`. Build with `-DSSD1351_CLOCK_DIV=0xF1` if a panel can't handle ÷1. |
| Extra init | `0xB2` enhance, `0xBB` precharge voltage, `0xB9` linear grey-scale table |
| SPI clock | a fractional PIO clock divider, so the 250 MHz system clock really gives 20 MHz. Don't raise the cap to 30–40 MHz: that overclocks the panel. |
| Frame writes | the column and row window and `WRITE_RAM` are re-sent every frame, which stops rolling lines from the panel's address pointer drifting |
| Tearing effect | optional `LCD_TE_PIN` or `LCD_VSYNC_PIN`. The current module has no TE pin; if a later board wires one, the driver waits for it before each transfer. |

## Brightness and power

On the OLED there is no backlight. Brightness is the panel's master contrast (command `0xC7`, levels 0–15), set by the loader from the player's setting. Don't dim the screen by drawing a translucent black layer: it costs time every frame and looks worse.

[Screen sleep](chilichip-os.md#screen-sleep) uses the driver's `set_display_brightness()` and `set_display_power()` (the SSD1351 display-off command), declared in `32blit-pico/display.hpp`. The ST7735S driver and the ST7789 driver below implement `set_display_power()` with their display-off and sleep commands. `display_brightness_supported()` tells the loader whether brightness works. [Sleep](sleep.md) also holds the display in reset.

## 2.0" TFT (ER-TFT020-3)

The bigger screen is an [EastRising ER-TFT020-3](https://www.buydisplay.com/2-inch-240x320-ips-tft-lcd-display-with-connector-fpc), a 2.0" IPS 320×240 ST7789 panel, mounted sideways on the TFT display module. It uses the same pins as the OLED. Build for it with:

```sh
cmake ... -DPICO_BOARD=chilichip_vgc -DBLIT_DISPLAY_DRIVER=dbi_st7789_scaled
```

Games start with a 128×128 framebuffer, so every existing game runs unchanged. A game can also [ask for any size](../guides/resolutions.md) up to 320×240, and [chili OS](chilichip-os.md#the-home-screen) uses 160×120 to fill the screen. The `dbi_st7789_scaled` driver scales each frame up and centres it:

| Game mode | On the panel | Scale |
| --------- | ------------ | ----- |
| hires 128×128 | 240×240, 40 px black bars left and right | 1.875× |
| lores 64×64 | 240×240 | 3.75× |
| `Resolution::r160x120` | 320×240, no bars | 2× |
| `Resolution::r240x136` | 320×181, black bars above and below | 1.333× |
| `Resolution::r320x240` | 320×240, no bars | 1× |

The scaling is nearest neighbour, so pixels stay sharp. At 1.875× most source pixels are 2 panel pixels wide and every eighth one is 1 pixel wide. The driver fills one line in the DMA interrupt, only when the source row changes, and sends it by DMA.

| Item | Setting |
| ---- | ------- |
| SPI clock | 62.5 MHz cap (`ST7789_MAX_CLOCK`), about 15 ms for 240×240, 20 ms for the whole panel |
| Rotation | `ST7789_ROTATION`, 90 (default) or 270, to suit how the panel is mounted |
| Colour order | `ST7789_BGR` 1 if red and blue are swapped |
| Tearing effect | the panel has no TE pin, so frames are sent every 20 ms |
| Backlight | on the module, switched on by the reset line. No dimming yet. |
| Screen sleep | `set_display_power()` uses the ST7789 sleep and display-off commands |

The scale helpers are in `32blit-pico/display/scale_map.hpp`. Check them on the host with:

```sh
cd 32blit-pico/display
g++ -std=c++17 -o /tmp/scale_map_test scale_map_test.cpp && /tmp/scale_map_test
```

The 2.0" TFT is the only screen from the next board on (decided 2026-11-27). The OLED driver stays the `chilichip_vgc` default until that board ships, because every console built so far has the OLED. Then `dbi_st7789_scaled` becomes the default.

### Bigger framebuffers

A game's normal framebuffer holds two 128×128 frames (64 KB). For a bigger size, `32blit-pico/framebuffer.cpp` makes one on the game's heap and hands it to the loader with `set_framebuffer()`. It holds two frames up to 160 KB, otherwise one. With one frame, the driver waits until it is sent before the game draws again. The code is part of the game, so the loader's API did not change.

The choice of framebuffer has a host test, `tests/framebuffer_test.cpp`, that runs with `ctest` on desktop builds.
