# Screen resolutions

Pick the size of your game's screen from a set of 30 retro resolutions. The set covers the sizes that fantasy consoles use, some classic consoles, and a few bigger sizes for games on a PC or phone. The biggest is 640×480.

```cpp
void init() {
  set_screen_mode(Resolution::r160x120);
}
```

That is all you need. `screen` now has the new size, and every platform scales it up to its own display.

![Eight of the sizes drawn over each other](../assets/resolutions.svg){ width="640" }

## Which one should I pick?

| Your game | Good choice | Why |
| --------- | ----------- | --- |
| Runs on every chilichip console | `r128x128` | The only big size the OLED consoles can show |
| Made for the console's 2.0" screen | `r160x120` | Fills the screen, and every pixel is exactly 2×2 |
| Needs more detail on the console | `r320x240` | Every pixel of the 2.0" screen, but slower and uses more memory |
| For PC and Android | `r320x180`, `r480x270` or `r640x360` | 16:9, and they fill a Full HD screen with whole pixels |
| Remake of a fantasy console game | See the tables below | Same size as the original |

## Sizes for the console

These work on the console with the 2.0" screen, and on desktop, web and Android. The last four columns are about the console.

| `Resolution::` | Fantasy consoles | Also used by | OLED | On the 2.0" screen | Frames in memory | Extra memory |
| -------------- | ---------------- | ------------ | ---- | ------------------ | ---------------- | ------------ |
| `r64x64` | Minicube64, nano Jammer | - | yes | 240×240 (3.75×) | 2 | standard |
| `r128x64` | Octo (CHIP-8) | Arduboy | yes | 320×160 (2.5×) | 2 | standard |
| `r128x128` | PICO-8, Bitsy, SCRIPT-8 | the console's OLED | yes | 240×240 (1.88×) | 2 | standard |
| `r160x90` | Picotron | - | no | 320×180 (2×) | 2 | 56 KB |
| `r160x96` | PS-8-32m | - | no | 320×192 (2×) | 2 | 60 KB |
| `r160x120` | MakeCode Arcade | 32blit `lores` | no | 320×240 (2×) | 2 | 75 KB |
| `r160x128` | LowRes NX, BASIC8 | - | no | 300×240 (1.88×) | 2 | 80 KB |
| `r160x144` | PQ93, tako80 | Game Boy | no | 266×240 (1.66×) | 2 | 90 KB |
| `r160x160` | WASM-4 | - | no | 240×240 (1.5×) | 2 | 100 KB |
| `r192x128` | LIKO-12, NEKO8 | - | no | 320×213 (1.67×) | 2 | 96 KB |
| `r240x135` | Picotron, CHROMA-60 | - | no | 320×180 (1.33×) | 2 | 127 KB |
| `r240x136` | TIC-80 | - | no | 320×181 (1.33×) | 2 | 128 KB |
| `r240x160` | Leikr | Game Boy Advance | no | 320×213 (1.33×) | 2 | 150 KB |
| `r256x192` | - | ZX Spectrum, Nintendo DS | no | 320×240 (1.25×) | 1 | 96 KB |
| `r256x224` | RICO-16, py16 | SNES | no | 274×240 (1.07×) | 1 | 112 KB |
| `r256x240` | Pixel Vision 8 | NES | no | 256×240 (1×) | 1 | 120 KB |
| `r280x160` | Riko4 | - | no | 320×182 (1.14×) | 1 | 88 KB |
| `r320x180` | RICO-16 | - | no | 320×180 (1×) | 1 | 112 KB |
| `r320x200` | MEG-4 | DOS games | no | 320×200 (1×) | 1 | 125 KB |
| `r320x224` | Hybrix | Mega Drive | no | 320×224 (1×) | 1 | 140 KB |
| `r320x240` | MicroW8, SmileBASIC | 32blit `hires` | no | 320×240 (1×) | 1 | 150 KB |

* **OLED:** the OLED and the 1.44" TFT are 128×128, so they refuse anything bigger.
* **On the 2.0" screen:** the size after scaling. The rest of the 320×240 panel is black. When the scale is not a whole number, some pixels come out wider than others.
* **Extra memory:** taken from your game's [448 KB](../console/storage.md#ram), on top of the standard 64 KB framebuffer.

!!! warning "Not tried on a real console yet"
    The driver for the 2.0" screen has not run on real hardware. The numbers above come from the code.

## Sizes for desktop, web and Android

The console refuses these.

| `Resolution::` | Fantasy consoles | Also used by | On a Full HD screen |
| -------------- | ---------------- | ------------ | ------------------- |
| `r256x256` | Pyxel, IBNIZ | - | 4× |
| `r320x256` | DX8 | Amiga (PAL) | 4× |
| `r384x216` | Prism-384 | - | 5×, fills it |
| `r384x224` | quadplay | - | 4× |
| `r400x240` | Nibble, SmileBASIC | Playdate | 4× |
| `r480x270` | Picotron, Continuum 93 | - | 4×, fills it |
| `r640x360` | Vircon32 | - | 3×, fills it |
| `r640x400` | MEG-4 | - | 2× |
| `r640x480` | DreamBox3D | VGA | 2× |

Some fantasy consoles have more than one mode, and some let you set any size. For a size that is not in the set, see [Other sizes](#other-sizes).

## When the device can't show it

`set_screen_mode(Resolution)` returns `false` if the device can't show that size. It then switches to `hires` (128×128 on the console), so your game still has a working screen.

```mermaid
flowchart LR
  A["set_screen_mode(Resolution::r160x120)"] --> B{"Does it fit the screen<br>and the memory?"}
  B -- yes --> C["screen is 160×120<br>returns true"]
  B -- no --> D["screen is 128×128<br>returns false"]
```

To support both screens, draw from `screen.bounds` instead of fixed numbers:

```cpp
void init() {
  // 160x120 on the 2.0" screen, 128x128 on the OLED
  set_screen_mode(Resolution::r160x120);
}

void render(uint32_t time) {
  screen.pen = Pen(0, 0, 0);
  screen.clear();

  Point centre(screen.bounds.w / 2, screen.bounds.h / 2);
  screen.pen = Pen(255, 255, 255);
  screen.text("Hello", minimal_font, centre, true, TextAlign::center_center);
}
```

## Memory and speed on the console

* Sizes up to 240×160 keep **two frames** in memory. Your game draws one while the other is sent to the screen.
* Bigger sizes keep **one frame**, so a framebuffer never takes more than 160 KB. Your game waits until the frame is sent before it draws the next one, which lowers the frame rate.
* Sending a frame to the 2.0" screen takes 13 to 20 ms, whatever size you pick, because the driver scales it to the panel first. That is about 50 frames a second at best.
* 320×240 has almost five times the pixels of 128×128. Drawing takes longer too.

Call `set_screen_mode()` in `init()`, before you load big assets, so there is a free block of memory for the framebuffer. If there isn't one, the call returns `false`.

You can change the size while the game runs. The new framebuffer is made before the old one is freed, so for a moment both are in memory.

## On each platform

| Platform | What happens |
| -------- | ------------ |
| Console | Scaled to the largest size that fits the screen, and centred |
| Desktop | The window takes the shape of the new size, at 2× or more. You can resize it. |
| Web | Scaled inside the page by a whole number. A game bigger than the page is shrunk to fit. |
| Android | Placed between or above the [touch controls](../setup/android.md#controls), scaled by a whole number |

![A 240×136 game with the touch controls](../assets/resolutions-touch.png){ width="480" }

Touch controls need room at the sides. A 16:9 size leaves the most room for the game on a phone held on its side.

## Other sizes

Pass a `Size` for anything that is not in the set. The same limits apply: 320×240 on the 2.0" screen, 640×480 on desktop, web and Android.

```cpp
if(!set_screen_mode(ScreenMode::hires, PixelFormat::RGB565, Size(200, 150))) {
  // refused: the screen has not changed
}
```

Unlike a `Resolution`, a refused `Size` does not switch to `hires`.

## Try them all

The [Resolutions example](../examples/index.md#resolutions) shows every size. Press left and right to change it.

```bash
cmake -B build.examples -S docs/examples
cmake --build build.examples --target resolutions
./build.examples/resolutions/resolutions
```

## See also

* [`set_screen_mode()`](../api/engine.md#screen-mode) in the API reference
* [Display driver](../console/display.md) for how the 2.0" screen is driven
* [A list of fantasy consoles](https://github.com/paladin-t/fantasy), where most of the sizes come from
