# FlatEngine

A collection of reverse engineered bundled games from Windows Vista/7. Name of project comes from the nickname of engine used in Purble Place.

Following games are supported:

- Purble Place
- Minesweeper
- Chess
- Mahjong
- InkBall

## Running

1. Download pre-built binary of the game
2. Supply the `.dll` files of the game you want to play or just replace existing executable with pre-built one.
3. Play!

## Building

### Requirements

- CMake and Ninja
- C++03 capable compiler

### MSVC

```sh
# x86
cmake --preset msvc-x86
cmake --build --preset msvc-x86
# x64
cmake --preset msvc-x64
cmake --build --preset msvc-x64
```

### MinGW

```sh
# x86
cmake --preset mingw-x86
cmake --build --preset mingw-x86
# x64
cmake --preset mingw-x64
cmake --build --preset mingw-x64
```

### Building individual games

By default the commands will build all games however if you are interested in compiling a specific one. Please use `--target` flag for this.

```sh
cmake --build --preset msvc-x64 --target PURBLEPLACE
cmake --build --preset msvc-x64 --target MINESWEEPER
cmake --build --preset msvc-x64 --target CHESS
cmake --build --preset msvc-x64 --target MAHJONG
cmake --build --preset msvc-x64 --target INKBALL
```

Replace `msvc-x64` with your configured build preset.

## License

[Sustainable Use License](LICENSE.md)
