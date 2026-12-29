# macOS quickstart

From a Mac to a game running in a window, then on the console.

!!! warning "Not tested on a Mac"
    We have no Mac to test on, and our CI stopped building for macOS on 27 December 2026. What we know:

    - The desktop build of the game template last passed in CI on 26 December 2026 (macOS 26, Apple silicon), with the same Homebrew SDL2 packages.
    - The console build commands were checked on Linux, with the Arm compiler in a different folder as on a Mac.
    - Nobody has followed this page from start to end on a Mac.

    Something wrong? [Open an issue](https://github.com/chili-chip/32blit-sdk/issues).

## 1. Install the tools

Install Apple's command line tools:

```bash
xcode-select --install
```

Install [Homebrew](https://brew.sh), then:

```bash
brew install git cmake pipx sdl2 sdl2_image sdl2_net
brew install --cask gcc-arm-embedded
pipx ensurepath
pipx install https://github.com/chili-chip/chilichip-cli/releases/download/v0.8.0/chilichip-0.8.0-py3-none-any.whl
```

Open a new terminal, so it finds the new `chilichip` command.

## 2. Make a game and run it

```bash
mkdir -p ~/projects && cd ~/projects
chilichip new my-game
cd my-game
cmake --preset linux
cmake --build out/build/linux
open out/build/linux/my-game.elf.app
```

`chilichip new` asks to download the SDKs it needs. Answer **y**. The preset is called `linux`, but it works with Apple's compiler too. The arrow keys move, **Z** is the A button.

!!! note "Why not `chilichip run`?"
    On a Mac the build makes an app, `my-game.elf.app`. chilichip CLI 0.8.0 looks for a plain file and stops with "there is no my-game.elf".

## 3. Put it on the console

```bash
cmake --preset vgc-blit -DCMAKE_ASM_COMPILER="$(command -v arm-none-eabi-gcc)"
cmake --build out/build/vgc-blit
```

The extra option is needed because the preset expects the Arm compiler in `/usr/bin`, and Homebrew puts it elsewhere.

1. Switch the console on and connect it with a USB-C data cable. A drive named **CHILICHIP** appears in Finder.
2. Copy `out/build/vgc-blit/my-game.blit` onto it.
3. Eject the drive. The console installs the game and shows it on the home screen.

## If something goes wrong

| Problem | Fix |
| ------- | --- |
| `chilichip: command not found` | Open a new terminal. Still missing: run `pipx ensurepath` and try again. |
| CMake cannot find `/usr/bin/arm-none-eabi-gcc` | Delete `out/build/vgc-blit` and run the command from step 3 with the extra option. |
| A tool or SDK is missing | Run `chilichip doctor`. It names what is missing and how to install it. |

Next: [what is in your new game](first-game.md#whats-in-the-template), then the [tutorials](../tutorials/index.md).
