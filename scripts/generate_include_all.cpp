#include <iostream>
#include <ostream>
#include <string>

using std::cin, std::cout;

int main() {
    while (!cin.eof()) {
        std::string s;
        cin >> s;
        if (s.empty())
            continue;

        cout << "#include \"" << s << "\"" << std::endl;
    }

    return 0;
}
