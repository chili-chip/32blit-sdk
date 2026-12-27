# Windows quickstart

From a clean Windows PC to a game running in a window, then on the console. Everything runs in **WSL**, Microsoft's Linux for Windows, because the game template and the console tools are made for Linux.

!!! info "What was tested"
    The Ubuntu commands (steps 2 to 4, up to the built `.blit`) were run on Ubuntu 24.04 (not inside WSL) with chilichip CLI 0.8.0 on 27 December 2026. The Windows parts were **not** run: installing WSL, the game window on the Windows desktop, and copying to the console. They follow Microsoft's docs, linked in each step. Something wrong? [Open an issue](https://github.com/chili-chip/32blit-sdk/issues).

## 1. Install WSL

You need Windows 11, or Windows 10 build 19044 or newer ([Microsoft: GUI apps on WSL](https://learn.microsoft.com/windows/wsl/tutorials/gui-apps#install-support-for-linux-gui-apps)).

Open **PowerShell as administrator** and run:

```powershell
wsl --install -d Ubuntu-24.04
```

Restart the computer, open **Ubuntu 24.04** from the Start menu, and choose a user name and password. If the command fails, see [Microsoft: install WSL](https://learn.microsoft.com/windows/wsl/install).

!!! note "Already have Ubuntu in WSL?"
    Check it with `cmake --version` after step 2: the game template needs CMake 3.28 or newer. Ubuntu 24.04 has it, Ubuntu 22.04 does not.

## 2. Install the tools

From here on, type everything in the **Ubuntu** window, not in PowerShell.

```bash
sudo apt update
sudo apt install git g++ cmake make pipx \
  libsdl2-dev libsdl2-image-dev libsdl2-net-dev \
  gcc-arm-none-eabi libnewlib-arm-none-eabi libstdc++-arm-none-eabi-newlib
pipx ensurepath
pipx install https://github.com/chili-chip/chilichip-cli/releases/download/v0.8.0/chilichip-0.8.0-py3-none-any.whl
```

Close the Ubuntu window and open it again, so it finds the new `chilichip` command.

## 3. Make a game and run it

```bash
mkdir -p ~/projects && cd ~/projects
chilichip new my-game
cd my-game
chilichip run
```

`chilichip new` asks to download the SDKs it needs. Answer **y**. The first build takes a minute or so, then a window opens with the game's title menu. The arrow keys move, **Z** is the A button.

Keep your games in `~/projects`, not under `/mnt/c`: Linux tools are much slower on Windows folders ([Microsoft: file systems](https://learn.microsoft.com/windows/wsl/filesystems#file-storage-and-performance-across-file-systems)).

## 4. Put it on the console

Build the console version and open its folder in File Explorer:

```bash
chilichip build --console
cd out/build/vgc-blit
explorer.exe .
```

1. Switch the console on and connect it with a USB-C data cable. A drive named **CHILICHIP** appears in Windows.
2. Copy `my-game.blit` onto it.
3. Eject the drive. The console installs the game and shows it on the home screen.

`chilichip run --console` does this in one step on Linux, but WSL cannot see USB devices without [extra setup](https://learn.microsoft.com/windows/wsl/connect-usb).

## If something goes wrong

| Problem | Fix |
| ------- | --- |
| `chilichip: command not found` | Open a new Ubuntu window. Still missing: run `pipx ensurepath` and try again. |
| No window opens, or an error about a display | In PowerShell: `wsl --update`, then `wsl --shutdown`, and open Ubuntu again. |
| A tool or SDK is missing | Run `chilichip doctor`. It names what is missing and how to install it. |

## Without WSL

The desktop version also builds with [Visual Studio](../setup/visual-studio.md), and the template's CI builds it on Windows on every push. The template has no preset for it, and console builds need WSL.

Next: [what is in your new game](first-game.md#whats-in-the-template), then the [tutorials](../tutorials/index.md).
