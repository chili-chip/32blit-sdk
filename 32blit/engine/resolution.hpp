#pragma once

#include <cstdint>

#include "../types/size.hpp"

namespace blit {

  /// Screen sizes a game can pick with set_screen_mode(). The value holds the width and height.
  ///
  /// Up to 128x128 fits every console. Up to 320x240 fits the console's 2.0" screen.
  /// The rest is for desktop, web and Android.
  enum class Resolution : uint32_t {
    r64x64   = 64 << 16 | 64,   // Minicube64, nano Jammer, LOWREZJAM
    r128x64  = 128 << 16 | 64,  // Octo (CHIP-8), Arduboy
    r128x128 = 128 << 16 | 128, // PICO-8, Bitsy, SCRIPT-8

    // console with the 2.0" screen
    r160x90  = 160 << 16 | 90,  // Picotron
    r160x96  = 160 << 16 | 96,  // PS-8-32m
    r160x120 = 160 << 16 | 120, // MakeCode Arcade, 32blit lores
    r160x128 = 160 << 16 | 128, // LowRes NX, BASIC8
    r160x144 = 160 << 16 | 144, // GB BASIC, PQ93, Game Boy
    r160x160 = 160 << 16 | 160, // WASM-4
    r192x128 = 192 << 16 | 128, // LIKO-12
    r240x135 = 240 << 16 | 135, // Picotron, CHROMA-60
    r240x136 = 240 << 16 | 136, // TIC-80
    r240x160 = 240 << 16 | 160, // Leikr, Game Boy Advance
    r256x192 = 256 << 16 | 192, // ZX Spectrum, Master System, Nintendo DS
    r256x224 = 256 << 16 | 224, // RICO-16, SNES
    r256x240 = 256 << 16 | 240, // Pixel Vision 8, NES
    r280x160 = 280 << 16 | 160, // Riko4
    r320x180 = 320 << 16 | 180, // RICO-16, 16:9
    r320x200 = 320 << 16 | 200, // MEG-4, DOS
    r320x224 = 320 << 16 | 224, // Hybrix, Mega Drive
    r320x240 = 320 << 16 | 240, // MicroW8, 32blit hires

    // desktop, web and Android only
    r256x256 = 256 << 16 | 256, // Pyxel, IBNIZ
    r320x256 = 320 << 16 | 256, // DX8, Amiga
    r384x216 = 384 << 16 | 216, // Prism-384, 16:9
    r384x224 = 384 << 16 | 224, // quadplay
    r400x240 = 400 << 16 | 240, // Nibble, SmileBASIC, Playdate
    r480x270 = 480 << 16 | 270, // Picotron, 16:9
    r640x360 = 640 << 16 | 360, // Vircon32, 16:9
    r640x400 = 640 << 16 | 400, // MEG-4, 16:10
    r640x480 = 640 << 16 | 480, // DreamBox3D, VGA
  };

  constexpr Size resolution_size(Resolution res) {
    return Size(int32_t(uint32_t(res) >> 16), int32_t(uint32_t(res) & 0xFFFF));
  }
}
