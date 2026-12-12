#!/usr/bin/env bash
set -euo pipefail

g++ @compile_flags.txt scripts/generate_include_all.cpp -o obj/generate_include_all.o
find library -name '*.hpp' | sort | obj/generate_include_all.o > tests/include_all.cpp
g++ @compile_flags.txt tests/include_all.cpp -c -o obj/include_all.o
g++ @compile_flags.txt tests/concept_checks.cpp -c -o obj/concept_checks.o

g++ @compile_flags.txt main.cpp -UHARNEL_DEBUG -o obj/main_rel.o
g++ @compile_flags.txt main.cpp -o obj/main_dbg.o

obj/bundle.o main.cpp main.standalone.cpp
g++ @compile_flags.txt main.standalone.cpp  -o obj/standalone.o
