#ifndef MSG_PARSER_HPP
#define MSG_PARSER_HPP

#include "iostream"

uint64_t parseBigEndian(const char* data, size_t offset) {
    uint64_t v = 0;
    for (size_t i = 0; i < offset; ++i) {
        v = (v << 8) | (unsigned char)data[i];
    }
    return v;
}

#endif