#!/usr/bin/env bash
set -euo pipefail

envsubst < compile_commands_template.json > compile_commands.json

# build tools
mkdir -p obj
g++ @compile_flags.txt scripts/bundle.cpp -o obj/bundle.o
g++ @compile_flags.txt scripts/generate_include_all.cpp -o obj/generate_include_all.o

# build and compile test cpps
find library -name '*.hpp' | sort | obj/generate_include_all.o > tests/include_all.cpp
g++ @compile_flags.txt tests/include_all.cpp -c -o obj/include_all.o
g++ @compile_flags.txt tests/concept_checks.cpp -c -o obj/concept_checks.o

# build main.cpp/main.standalone.cpp
g++ @compile_flags.txt main.cpp -UHARNEL_DEBUG -o obj/main_rel.o
g++ @compile_flags.txt main.cpp -o obj/main_dbg.o
obj/bundle.o main.cpp main.standalone.cpp
g++ @compile_flags.txt main.standalone.cpp  -o obj/standalone.o
