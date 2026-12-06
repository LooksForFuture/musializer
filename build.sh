#!/bin/sh

set -xe

CFLAGS="-std=c99 -Wall -Wextra -Wpedantic -Ithirdparty/raylib/src/"
LIBS="-lglfw -lX11 -lXi -lXrandr -lm -ldl -lGL -lopenal \
-lpthread"

mkdir -p bin/
cc $CFLAGS -o bin/libplug.so -fPIC -shared src/plug.c bin/libraylib.so.600 $LIBS
cc $CFLAGS -o bin/musializer src/main.c src/plug.c bin/libraylib.so.600 $LIBS
