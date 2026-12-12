#include <cassert>
#include <deque>
#include <fstream>
#include <iostream>
#include <ostream>
#include <set>
#include <string>

using std::cin, std::cout;

void dfs(std::string &path, std::set<std::string> &visited, std::deque<std::string> &lines);

int main(int argc, char *argv[]) {
    assert(argc == 3);
    std::string input(argv[1]), output(argv[2]);

    std::deque<std::string> lines;
    std::set<std::string> visited;
    dfs(input, visited, lines);

    std::ofstream file(output);
    while (!lines.empty()) {
        auto curr = lines.front();
        lines.pop_front();
        if (lines.size() >= 1 && curr.length() == 0 && lines.front().length() == 0)
            continue;

        file << curr << std::endl;
    }

    return 0;
}

void dfs(std::string &path, std::set<std::string> &visited, std::deque<std::string> &lines) {
    visited.insert(path);
    std::ifstream file(path);
    assert(file.is_open());

    std::string line;
    while (std::getline(file, line)) {
        if (line == "#pragma once")
            continue;

        if (line.starts_with("#include \"") && line.ends_with("\"")) {
            std::string path_include = line.substr(10, line.size() - 11);
            cout << "Including " << path_include << std::endl;
            if (!visited.contains(path_include))
                dfs(path_include, visited, lines);

            continue;
        }

        lines.push_back(line);
    }
}
