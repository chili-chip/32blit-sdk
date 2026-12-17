# Native part of the Android app: SDL2 and one 32blit game.
# Gradle passes GAME_DIR (the game's source folder).
cmake_minimum_required(VERSION 3.22)
project(blit-android C CXX)

if(NOT GAME_DIR)
  message(FATAL_ERROR "GAME_DIR not set. Build with: ./gradlew assembleDebug -Pgame=path/to/game")
endif()

include(FetchContent)

# SDL2 and its add-ons, at pinned tags. The Java files in
# src/main/java/org/libsdl/app come from the same SDL tag: update them together.
FetchContent_Declare(SDL2
  GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
  GIT_TAG release-2.32.10
  GIT_SHALLOW TRUE
)
FetchContent_Declare(SDL2_image
  GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
  GIT_TAG release-2.8.8
  GIT_SHALLOW TRUE
)
FetchContent_Declare(SDL2_net
  GIT_REPOSITORY https://github.com/libsdl-org/SDL_net.git
  GIT_TAG release-2.2.0
  GIT_SHALLOW TRUE
)

# SDL itself is a shared library (SDLActivity loads libSDL2.so),
# the add-ons are linked into the game.
set(SDL_SHARED ON CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(SDL2)

# the static add-ons look for SDL2::SDL2-static: point them at the shared SDL
add_library(SDL2::SDL2-static ALIAS SDL2)

set(BUILD_SHARED_LIBS OFF)
set(SDL2IMAGE_SAMPLES OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_VENDORED OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_AVIF OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_JXL OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_TIF OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_WEBP OFF CACHE BOOL "" FORCE)
set(SDL2NET_SAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(SDL2_image SDL2_net)

# The game finds this SDK, not another copy.
set(32BLIT_DIR ${CMAKE_CURRENT_LIST_DIR}/../.. CACHE PATH "" FORCE)

add_subdirectory(${GAME_DIR} game)

# SDLActivity loads libmain.so. Gradle passes BLIT_TARGET when the folder has
# more than one game. Games often set their own suffix (.elf), so set it back
# here, after the game's CMakeLists.txt has run.
get_property(BLIT_TARGETS GLOBAL PROPERTY BLIT_ANDROID_TARGETS)
if(NOT BLIT_TARGET)
  list(LENGTH BLIT_TARGETS COUNT)
  if(NOT COUNT EQUAL 1)
    message(FATAL_ERROR "Found games: ${BLIT_TARGETS}. Pick one with -Ptarget=<name>.")
  endif()
  set(BLIT_TARGET ${BLIT_TARGETS})
endif()
set_target_properties(${BLIT_TARGET} PROPERTIES OUTPUT_NAME main PREFIX lib SUFFIX .so)
