python3 scripts/bundle.py main.cpp > main.standalone.cpp
g++ -std=gnu++26 -I. -g -O0 -fsanitize=undefined -D_GLIBCXX_DEBUG -DHARNEL_DEBUG -Wall -Wextra -Wsign-conversion main.cpp -o obj/main.o
