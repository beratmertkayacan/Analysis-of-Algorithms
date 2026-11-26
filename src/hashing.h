// Hash modülünün #ifndef HASHING_H
#define HASHING_H

#include <cstdint>
#include <string>

// Normalleştirilmiş bir kelimenin hash değerini üretir.
std::uint64_t hashWord(const std::string& word);

#endifarayüzü: kendi yazdığımız hash fonksiyonlarının ve gerekirse hash tablosunun bildirimleri.
