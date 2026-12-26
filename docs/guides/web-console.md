# The console in a web page

The console page on [chilichip.eu](https://chilichip.eu/console/) runs the real chili OS and real games in the browser. Every button works like on the console: the OS launches games, Select opens the system menu, holding Select quits to home, and holding Start puts the console to sleep.

| Home screen | System menu in a game |
| --- | --- |
| ![The chili OS home screen in the browser](../assets/web-console/home.png) | ![The system menu over Snek](../assets/web-console/system-menu.png) |

This guide explains how that works, so you can build your own game for the page or put the console on another site.

## How it works

The OS and each game are separate WebAssembly builds of the SDL host (`32blit-sdl`). The page loads the OS first. When the OS launches a game, the page loads that game as a second module and pauses the OS. When the game quits, the page drops it and the OS carries on where it was.

```mermaid
sequenceDiagram
  participant Page
  participant OS as OS module (vgc-os)
  participant Game as Game module
  Page->>OS: start, with a .blit file per game in its file system
  OS->>Page: Module.onLaunch("snek.blit")
  Note over OS: pauses its main loop
  Page->>Game: start
  Game->>Page: Module.onQuit() (Select held, or Quit to home)
  Page->>OS: _blit_web_resume()
```

The `.blit` files the OS lists hold only the game header and the metadata (title, icon, cover). The OS reads them like real games. The game's code comes from its web build.

All of this is in `32blit-sdl/Web.cpp`. It only builds with Emscripten.

## The buttons

| Console | `Module.VirtualKeys` | On the page |
| --- | --- | --- |
| D-pad | `w` `a` `s` `d` | |
| A, B, X, Y | `z` `x` `c` `v` | |
| Start | `2` | MENU. Hold it for 2 s to sleep, and for 1 s to wake. |
| Select | `1` | HOME. A short press opens the system menu in a game. Hold it for 1 s to quit to home. |

The page sets `Module.VirtualKeys` to an object of keys that are down, for example `{ z: true }`. The module reads it every frame.

Sleep is up to the page. The console resets when it sleeps, so the page stops both modules and starts the OS again on wake. Buttons held while waking are hidden until they are let go, as on the console.

## The system menu

A short press of Select in a game opens the same menu as on the console: Resume, Volume, Brightness and Quit to home. It is drawn with the OS theme from `launcher-shared`. The game is paused and muted while it is open. The OS itself uses Select for its own screens, so the menu never opens over the OS.

## Build a game for the page

Build with Emscripten and turn on `BLIT_WEB_MODULE`:

```sh
mkdir build.web && cd build.web
emcmake cmake .. -D32BLIT_DIR=/path/to/32blit-sdk -DBLIT_WEB_MODULE=ON
make
```

This makes an ES module that exports `createBlit()` and a `.wasm` file. Without the option you get the usual web page with its own on-screen buttons.

!!! note
    Games made from the game template set the output to `game.html`. With `BLIT_WEB_MODULE` that file is still the ES module. Rename it to `game.mjs`.

For the OS, build the `vgc-os` target of this repository the same way.

## What the page provides

The page passes these on the object it gives to `createBlit()`. All are optional.

| Field | Used for |
| --- | --- |
| `VirtualKeys` | Buttons that are down, see above. |
| `onLaunch(path)` | The OS launches a game. Return `true` if the page starts it. |
| `onQuit()` | The game has quit. Its `on_quit` handler has run, so it has saved. |
| `settings` | `{ brightness, volume, sleep_timeout }`, as in `blit::SystemSettings`. |
| `onSettings(settings)` | Settings changed in the OS or the system menu. The page keeps them and dims the screen for brightness. |

And it can call these:

| Function | What it does |
| --- | --- |
| `_blit_web_screen()` | Address of 5 numbers: the screen's data, width, height, `PixelFormat` and palette. The page copies the pixels from `HEAPU8` and draws them. |
| `_blit_web_resume()` | Carry on in the OS after the game quit. |
| `_blit_web_stop()` | Stop the module and its sound, without saving. For sleep. |

The page draws the screen itself, scaled to the 2.0" panel (320 × 240) the same way as the console: the OS is 160 × 120 and fills it, and a 128 × 128 game fills the height with black bars at the sides. It also sets two SDL environment variables before the module starts:

```js
ENV.SDL_EMSCRIPTEN_KEYBOARD_ELEMENT = '#no-keyboard'; // SDL must not take the page's keys
ENV.SDL_RENDER_DRIVER = 'software';                   // no WebGL context for a window nobody sees
```

Saves go to IndexedDB, as on the usual web page: mount `IDBFS` on `/libsdl` in `preRun`.

The chilichip.eu version of the page is `assets/js/console/web-console.js` in [chili-website](https://github.com/chili-chip/chili-website). `scripts/console-web/build.sh` there builds the OS and the games.
