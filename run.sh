#!/usr/bin/env bash
set -euo pipefail

g++ @compile_flags.txt scripts/bundle.cpp -o obj/bundle.o
g++ @compile_flags.txt -DHARNEL_DEBUG main.cpp -o obj/main.o
obj/bundle.o main.cpp main.standalone.cpp
