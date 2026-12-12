g++ -std=gnu++26 -I. -g -c -O0 -Wall -Wextra -Wsign-conversion tests/concept_checks.cpp
g++ -std=gnu++26 -I. -g -O0 -Wall -Wextra -Wsign-conversion main.cpp -o main.o
g++ -std=gnu++26 -I. -g -O0 -DHARNEL_DEBUG -Wall -Wextra -Wsign-conversion main.cpp -o main.o
