#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
dir=$(mktemp -d)
trap 'rm -f "$dir/check"; rmdir "$dir"' EXIT
"${CXX:-c++}" -std=c++20 -DHAYBOX_MACOS_HID -Itests/host -Iinclude -IHAL/pico/include \
    tests/host/check.cpp HAL/pico/src/comms/DInputBackend.cpp \
    src/core/CommunicationBackend.cpp src/core/ControllerMode.cpp src/core/InputMode.cpp \
    src/core/InputSource.cpp src/core/socd.cpp src/modes/Melee20Button.cpp \
    src/modes/MeleeLimits.cpp src/modes/ProjectM.cpp src/modes/FgcMode.cpp -o "$dir/check"
"$dir/check"
