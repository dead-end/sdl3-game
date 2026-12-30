## emsdk

Description of the installation:

https://emscripten.org/docs/getting_started/downloads.html

```sh
git clone https://github.com/emscripten-core/emsdk.git

cd emsdk

git pull

./emsdk install latest

./emsdk activate latest

source ./emsdk_env.sh
```

To build !! Does not work

```sh
embuilder build sdl3_ttf
```

## VS Code

VS Code does not find the sdl.h files, because they are installed with emsdk.

Strg + Umschalt + P

C/C++: Configuration edit (JSON)

add to includePath

"${userHome}/Desktop/emsdk/upstream/emscripten/cache/sysroot/include"

## Build

```sh
source $HOME/Desktop/emsdk/emsdk_env.sh

make clean && make BUILD_TYPE=Debug && make run
```

## Website

[https://dead-end.github.io/sdl3-game-web/root/index.html](https://dead-end.github.io/sdl3-game-web/root/index.html)

## Hexagon informations

[https://www.redblobgames.com/grids/hexagons/](https://www.redblobgames.com/grids/hexagons/)
