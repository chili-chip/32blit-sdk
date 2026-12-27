# Publishing a game

A finished game is a single `.blit` file. This guide covers building releases, versioning, and making sure the file works on players' consoles. Players can get the file in two ways:

* **From [Chili Platform](https://platform.chilichip.eu).** You upload a build, a reviewer checks it, and players get it in their library. See [Publish on Chili Platform](#publish-on-chili-platform).
* **Directly from you**, for example from a GitHub release. They copy it onto their console's drive, eject, and it installs.

## Releases with the template's CI

Games made from the [game template](https://github.com/chili-chip/game-template) come with a GitHub Actions workflow that builds every target on every push:

| Job | Output |
| --- | ------ |
| VGC (.blit) | `game.blit`, uploaded as the `game-blit` workflow artifact, and checked to be an RP2350 `.blit` |
| VGC | a standalone `game.uf2`, uploaded as `game-uf2` |
| Linux, Visual Studio | desktop builds |
| Emscripten | a web build, deployed to GitHub Pages on pushes to `main` |
| STM32 | a build for the original 32blit handheld |

To release:

1. Bump `version` in `metadata.yml`.
2. Push, and check the workflow is green.
3. On GitHub, **Releases → Draft a new release**, tag it with the version (for example `v1.1.0`), and publish.

Publishing the release runs the workflow again, which attaches `game.blit` plus a zip and tarball for each platform to the release. Point players at the `.blit`, or let the workflow [upload it to Chili Platform](#upload-a-build) too.

For the web build, enable GitHub Pages for the repository with **Settings → Pages → Source: GitHub Actions**. Set `url` in `metadata.yml` to the page so players can find it.

## Publish on Chili Platform

You need a platform account with a verified email address.

1. Open [C++ games](https://platform.chilichip.eu/sdk-games) and make a game with its title. The number at the end of its address is the game's id.
2. [Upload a build](#upload-a-build).
3. Wait for the [review](#review).
4. Set the approved build live on **testing**, try it on your console, then set it live on **public**. See [Testing, public and rollback](#testing-public-and-rollback).

The first build on public releases the game. After that you can [list it on the marketplace](https://platform.chilichip.eu/help/sell-a-game), free or paid.

### Upload a build

Upload a release build, not a Debug one (see the [checklist](#checklist)). There are three ways, and all of them give the same result:

| From | How |
| ---- | --- |
| The website | On the game's page, choose the file, say what changed, and press **Upload build**. |
| A terminal | `chilichip publish game.blit --game 12 --note "New level"`, with the [chilichip CLI](https://cli.chilichip.eu/publish/) 0.9.0 or newer |
| GitHub Actions | The game template uploads the `.blit` when you publish a GitHub release. [Set it up](https://github.com/chili-chip/game-template#publish-from-ci) once with a secret and a variable. |

The terminal and CI need an **upload token**. Make one on the game's page under **Upload tokens for CI**. It works for that one game and can't set a build live on public. If it leaks, revoke it there.

The platform refuses a file that isn't built for the ChiliChip console, has no metadata, is damaged, is over 8 MB, or has the category `launcher`. A game keeps up to 20 builds; delete old ones on its page.

### Review

A C++ game is native code, so every build is checked before players can get it, updates included:

1. **An automatic security check** runs the game's first frames in an emulator and looks for things a game should never do, such as writing to flash or to the loader's memory. It starts every six hours. A build that fails can't go live.
2. **A person** plays the build on a console and approves or rejects it. There is no fixed time for this step.

You get an email with the result and the reviewer's note. If a build is rejected, fix the game and upload a new build: the platform refuses the same file again. A reviewer can also reject a build that is already live, and consoles then stop getting it.

To avoid a rejection, go through the [checklist](#checklist) first.

### Testing, public and rollback

An approved build can go live on two branches:

| Branch | Who gets it | Where you set it |
| ------ | ----------- | ---------------- |
| `testing` | you and the testers you add by username | the game's page, or `chilichip set-live 3 --game 12` |
| `public` | everyone who has the game | only the game's page |

To roll back, set an older approved build live again.

### Builds and versions

The platform numbers your builds 1, 2, 3 and so on. That number is for you and the reviewer. Players see `version` from `metadata.yml`, so change it for every release.

Keep `title` and `author` in `metadata.yml` the same in every build. The console decides by them whether a file updates an installed game, so a build with a new title or author installs as a second game next to the old one.

## Versions and updates

* Keep the `title` and `author` the same across releases. Installing a `.blit` with the same title and author replaces the installed copy and keeps its saves; a different title or author installs as a separate game. (Saves are kept by title alone.)
* Use `version` for what players see on the info page. The console doesn't compare versions: any build that differs from the installed one replaces it, and copying the exact same build again just removes the copy from the drive.
* If your save layout changes, keep a `version` field in your save struct and convert old saves (see [Saving progress](../tutorials/saving.md#loading)).

## Compatibility with players' consoles

Each `.blit` records the API version of the SDK it was built with, and a console only installs games whose API version is the same as or older than its loader's. A newer game shows "Needs a system update", whether or not it uses the new calls.

| API | Added | Calls |
| --- | ----- | ----- |
| 0.3 | battery, USB and settings | `get_battery_level()`, `get_battery_voltage()`, `is_usb_connected()`, `get_system_settings()`, `set_system_settings()` |
| 0.4 | system info | `get_system_info()` |
| 0.5 | save on quit | `on_quit` |

Older games keep working on newer loaders. A game built with this SDK (API 0.6) needs a loader from API 0.6 onwards. If players see "Needs a system update", they should update the loader (see [Flashing and the loader](../console/flashing.md#updating-the-os)); alternatively, build with the older SDK version their loader came with.

## Checklist

* [ ] `title`, `author`, `description` and `version` filled in; title short enough to read under the cover.
* [ ] A 128×96 cover that reads well when scaled down, and an 8×8 icon.
* [ ] Tested on a console, not just the desktop build: speed, memory and controls.
* [ ] Saves at checkpoints and in `on_quit`, and loads cleanly with no save present.
* [ ] Doesn't use HOME. MENU pauses, if the game has a pause menu.
* [ ] Volume is reasonable at the console's default volume.
* [ ] A release build: the template's presets build Debug, so build releases with `-DCMAKE_BUILD_TYPE=Release` or from CI, which uses Release.
