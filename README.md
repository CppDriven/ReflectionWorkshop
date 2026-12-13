# Reflection Workshop

This repo contains many examples used during my "Gentle Introduction to C++ Reflection" talks, and the extended workshop on that topic.
The code runs both on Linux and Windows, Linux is my main platform.
The compiler used is gcc 16, and for windows it's MinGW port (see winlibs.com)

The cmake system already contains place-holders for using the clang compiler, at this moment the latest clang (23) does not support reflection yet.

We are also using modern C++ features like println and import std (both C++23).

## How to build 
The system is using cmake presets.

### Generate build system and build
Do it all in one go with the workflow preset.

``` sh
cmake --workflow --preset gcc-release
```

### Do it in seperate steps

``` sh
cmake --preset gcc-release
```

and

``` sh
cmake --build --preset gcc-release
```

