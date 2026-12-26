if [ ! -f vs/sdl/include/SDL_net.h ]; then
    curl -L https://github.com/libsdl-org/SDL/releases/download/release-2.28.5/SDL2-devel-2.28.5-VC.zip -o SDL2.zip
    curl -L https://github.com/libsdl-org/SDL_image/releases/download/release-2.8.12/SDL2_image-devel-2.8.12-VC.zip -o SDL2_image.zip
    curl -L https://github.com/libsdl-org/SDL_net/releases/download/release-2.2.0/SDL2_net-devel-2.2.0-VC.zip -o SDL2_net.zip

    # GitHub's Windows runners no longer have unzip, but they have 7-Zip
    extract() {
        if command -v unzip >/dev/null; then unzip -o "$1" -d vs/sdl; else 7z x -y -ovs/sdl "$1"; fi
    }
    extract SDL2.zip
    extract SDL2_image.zip
    extract SDL2_net.zip

    # move dirs up
    mv vs/sdl/SDL2-2.28.5/* vs/sdl
    cp -r vs/sdl/SDL2_image-2.8.12/* vs/sdl
    cp -r vs/sdl/SDL2_net-2.2.0/* vs/sdl
fi