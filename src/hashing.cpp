#include "hashing.h"

std::uint64_t hashWord(const std::string& word) {
    std::uint64_t hash = 0;

        const std::uint64_t base = 31;

    for (unsigned char character : word) {
        hash = hash * base + character;
    }

    return hash;
}
