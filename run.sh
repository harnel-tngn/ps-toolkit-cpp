g++ -std=gnu++26 -I. -g -O0 -fsanitize=undefined -D_GLIBCXX_DEBUG -DHARNEL_DEBUG -Wall -Wextra -Wsign-conversion main.cpp -o main.o \
    && python3 bundle.py main.cpp > main.standalone.cpp
