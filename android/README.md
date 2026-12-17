# Android app

Builds any 32blit game as an Android app (APK or AAB), with touch controls.

```shell
./gradlew assembleDebug -Pgame=/path/to/my-game
```

Full guide: [docs/setup/android.md](../docs/setup/android.md) (also on https://sdk.chilichip.eu/setup/android/).

The Java files in `app/src/main/java/org/libsdl/app` are SDL's own, from the same tag
that `app/CMakeLists.txt` fetches (zlib licence, see `LICENSE.txt` there). Update them together.
