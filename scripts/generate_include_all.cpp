#include <iostream>
#include <string>

using std::cin, std::cout;

int main() {
    while (!cin.eof()) {
        std::string s;
        cin >> s;
        if (s.empty())
            continue;

        cout << "#include \"" << s << "\"\n";
    }

    return 0;
}
