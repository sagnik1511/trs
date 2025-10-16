#ifndef MD_UTILS_HPP
#define MD_UTILS_HPP

#include <string>

std::string strip(std::string str, char character = ' ', bool left = true, bool right = true) {
    int l = 0, r = str.size() - 1;

    while (left && (l <= r)) {
        if (str[l] != character) {
            break;
        } else {
            ++l;
        }
    }

    while (right && (l <= r)) {
        if (str[r] != character) {
            break;
        } else {
            --r;
        }
    }

    if (l <= r) {
        return str.substr(l, r - l + 1);
    }
    return "";
}

std::string lstrip(std::string str, char character = ' ') {
    return strip(str, character, true, false);
}

std::string rstrip(std::string str, char character = ' ') {
    return strip(str, character, false, true);
}

#endif