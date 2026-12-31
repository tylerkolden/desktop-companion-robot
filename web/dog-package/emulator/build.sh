#!/bin/sh
# Compile the real Dog program for the web page.  Needs: pip install ziglang
#   sh build.sh OUT.wasm [folder with Dog.ino and Web.ino] [RobotLessons/src]
set -e
here=$(cd "$(dirname "$0")" && pwd); root=$here/../../..
dog=${2:-$root/lessons/sketches/Dog}; lib=${3:-$root/lessons/lib/RobotLessons/src}
${PYTHON:-python3} -m ziglang c++ -target wasm32-wasi -mexec-model=reactor -Oz -std=gnu++20 -fno-exceptions -fno-rtti -Wno-everything \
  -I"$here/stubs" -I"$lib" -I"$dog" "$here/emulator.cpp" -o "$1" -s -Wl,--export-dynamic -Wl,--strip-all
