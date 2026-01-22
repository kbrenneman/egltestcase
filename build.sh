#!/bin/sh
rm -rf build
cmake -B build -S .
cmake --build build || exit 1

QT_QPA_PLATFORM=xcb ./build/egltestcase &
QT_QPA_PLATFORM=wayland ./build/egltestcase &
