# Building for Android

Any game made with this SDK can be built as an Android app (APK or AAB).
The app uses the same SDL2 code as the desktop build. Phones have no buttons,
so the app draws touch controls under the game.

<div class="grid" markdown>

![Touch controls with the phone upright](../assets/android-touch-portrait.png){ width="260" }

![Touch controls with the phone on its side](../assets/android-touch-landscape.png){ width="520" }

</div>

*Chili Catch from the [game SDK](https://game-sdk.chilichip.eu/) with touch controls. The D-pad lights up while held.*

## How it works

```mermaid
flowchart LR
    game["Your game folder<br/>CMakeLists.txt + metadata.yml"] --> gradle
    subgraph sdk["32blit-sdk/android"]
        gradle["Gradle (app/build.gradle)"] --> cmake["CMake (app/CMakeLists.txt)"]
        cmake --> sdl["SDL2, SDL2_image, SDL2_net<br/>(fetched at pinned tags)"]
        cmake --> hal["32blit SDL target<br/>+ touch controls"]
    end
    gradle --> apk["APK / AAB"]
```

| Part | Where | What it does |
|---|---|---|
| Gradle project | [`android/`](https://github.com/chili-chip/32blit-sdk/tree/master/android) | Builds one game into an app. Reads the name, version and icon from `metadata.yml`. |
| Native build | `android/app/CMakeLists.txt` | Fetches SDL2, then adds your game folder. Your game is built as `libmain.so`. |
| SDL Java code | `android/app/src/main/java/org/libsdl/app` | SDL's own `SDLActivity`. Copied from the same SDL tag. |
| Touch controls | `32blit-sdl/TouchControls.cpp`, `TouchLayout.cpp` | D-pad, A/B/X/Y, Select and Start. On by default on Android. |

Your game code does not change. `blit_executable` already makes a shared library on Android.

## What you need

| Tool | Version | Notes |
|---|---|---|
| JDK | 17 or newer | Android Studio ships one. |
| Android SDK | platform 36 | Set `ANDROID_HOME`, or add `sdk.dir` to `android/local.properties`. |
| Android NDK | 28.2.13676358 | Gradle installs it on the first build if the SDK licences are accepted. |
| CMake | 3.22.1 (from the SDK) | Gradle installs it too. |
| 32blit tools | latest | `pip3 install 32blit`, same as for the other builds. |
| git | any | CMake clones SDL2 on the first build. |

The easiest way to get the SDK is [Android Studio](https://developer.android.com/studio).
Without it, install the [command line tools](https://developer.android.com/tools/sdkmanager) and run:

```shell
sdkmanager "platforms;android-36" "build-tools;36.0.0" "ndk;28.2.13676358" "cmake;3.22.1"
```

## Build a debug APK

Run Gradle from the `android` folder of this SDK and point it at your game:

```shell
cd 32blit-sdk/android
./gradlew assembleDebug -Pgame=/path/to/my-game
```

The APK is in `android/app/build/outputs/apk/debug/app-debug.apk`.
Install it on a phone with USB debugging on:

```shell
adb install -r app/build/outputs/apk/debug/app-debug.apk
```

The first build takes a few minutes: it clones and builds SDL2 for each ABI.
Later builds are quick.

!!! tip "Build only for your phone"
    Add `-Pabis=arm64-v8a` to build one ABI. Almost every phone from the last
    years is `arm64-v8a`. Use `x86_64` for the Android emulator.

### Options

Pass these with `-P<name>=<value>`.

| Option | Default | Use |
|---|---|---|
| `game` | (required) | Your game folder, with its `CMakeLists.txt`. Relative paths start from where you run `gradlew`. |
| `target` | the only game | The CMake target, when the folder builds more than one game. |
| `metadata` | `<game>/metadata.yml` | The metadata file, when it is not in the game folder. |
| `appId` | `eu.chilichip.<title>` | Android application id. Pick your own before you publish. It can never change after that. |
| `versionCode` | from `version` | A whole number that must go up with every Play Store upload. `v1.2.3` gives `10203`. |
| `abis` | `arm64-v8a,armeabi-v7a,x86_64` | ABIs to build. |
| `cmakeArgs` | none | Extra CMake arguments, separated by spaces. |

### What comes from `metadata.yml`

| `metadata.yml` | Android app |
|---|---|
| `title` | App name on the home screen |
| `version` | `versionName` (and `versionCode`) |
| `icon.file` | Launcher icon, scaled up by a whole number on a black tile |

### Examples

=== "game-template"

    ```shell
    ./gradlew assembleDebug -Pgame=../../game-template
    ```

=== "Game SDK demo (Chili Catch)"

    The game SDK repo builds several games, so pick one:

    ```shell
    ./gradlew assembleDebug \
      -Pgame=../../chili-game-sdk \
      -Ptarget=chili-demo \
      -Pmetadata=../../chili-game-sdk/examples/demo/metadata.yml \
      -PcmakeArgs=-DCHILI_GAME_SDK_EXAMPLES=ON
    ```

## Controls

| Input | How |
|---|---|
| Touch | On-screen D-pad, A/B/X/Y, Select (Home) and Start (Menu). Many fingers at once work. |
| Gamepad | Bluetooth or USB gamepads work like on the desktop. |
| Back button or gesture | Menu (pause). |

The layout follows the screen. Upright, the game is on top and the controls are below.
On its side, the game is in the middle with the controls at the sides.
The game is always scaled by a whole number, so pixels stay sharp.
A wider [screen resolution](../guides/resolutions.md) such as 320×180 uses more of a phone's screen.

To try the touch controls on the desktop, start any desktop build with `--touch`.
The mouse then acts as one finger.

## Saves

`blit::Save` and files written under the save path go to the app's private storage
(`SDL_GetPrefPath`). They stay when the app updates and go away when it is uninstalled.

## Release builds for the Play Store

The Play Store wants a signed Android App Bundle (AAB).

1. Make an upload key once, and keep it safe:

    ```shell
    keytool -genkeypair -v -keystore upload.jks -alias upload -keyalg RSA -keysize 2048 -validity 10000
    ```

2. Build and sign the bundle. Gradle's own signing options work, so no extra setup is needed:

    ```shell
    ./gradlew bundleRelease -Pgame=/path/to/my-game -PappId=com.example.mygame \
      -Pandroid.injected.signing.store.file=/path/to/upload.jks \
      -Pandroid.injected.signing.store.password=... \
      -Pandroid.injected.signing.key.alias=upload \
      -Pandroid.injected.signing.key.password=...
    ```

3. Upload `android/app/build/outputs/bundle/release/app-release.aab` in the
   [Play Console](https://play.google.com/console).

`assembleRelease` with the same options makes a signed APK for other stores or sideloading.

!!! warning "Never commit the key"
    Keep `upload.jks` and its passwords out of git. In CI, store them as secrets.

## Troubleshooting

| Problem | Fix |
|---|---|
| `Say which game to build` | Add `-Pgame=path/to/game`. |
| `Found games: a;b. Pick one with -Ptarget=<name>` | The folder builds more than one game. Add `-Ptarget`. |
| `32Blit tools not found!` | `pip3 install 32blit`. Gradle runs CMake with your `PATH`. |
| `SDK location not found` | Set `ANDROID_HOME` or write `sdk.dir=/path/to/sdk` in `android/local.properties`. |
| Game starts black, then closes | Check `adb logcat -s SDL SDL/APP`. |

## Limits

- One game per app. Handler apps that open game files (`.rpg`, `.bitsy`) need a file picker first.
- No multiplayer link cable (`--listen`/`--connect`) on Android.
- The touch layout is fixed. There is no setting to move or resize buttons yet.
