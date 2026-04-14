#include "help.hpp"

#include <string>

namespace help {

void eraseFreeSpace(std::string &str) {
    for (size_t i = 0; i < str.length(); i++) {
        if (isspace(str[i])) {
            str.erase(i, 1);
            i--;
        }
    }
}

};
