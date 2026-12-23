#!/usr/bin/env bash
# Build and launch the terminal simulator from any working directory.
set -eu
cd "$(dirname "$0")/.."
mkdir -p .pio/build/simulator
g++ -std=c++11 -Wall -Wextra -Werror -Iinclude \
    src/core/*.cpp src/engines/*.cpp simulator/main.cpp \
    -o .pio/build/simulator/mimo
exec .pio/build/simulator/mimo
