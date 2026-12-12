g++ -std=gnu++26 scripts/generate_include_all.cpp -o obj/generate_include_all.o
find library -name *.hpp | obj/generate_include_all.o > tests/include_all.cpp
g++ -std=gnu++26 -I. -g -c -O0 -Wall -Wextra -Wsign-conversion tests/include_all.cpp -o obj/include_all.o
g++ -std=gnu++26 -I. -g -c -O0 -Wall -Wextra -Wsign-conversion tests/concept_checks.cpp -o obj/concept_checks.o

g++ -std=gnu++26 -I. -g -O0 -Wall -Wextra -Wsign-conversion main.cpp -o obj/main_rel.o
g++ -std=gnu++26 -I. -g -O0 -Wall -Wextra -Wsign-conversion -DHARNEL_DEBUG main.cpp -o obj/main_dbg.o
