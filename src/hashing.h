// Hash modülünün arayüzü: kendi yazdığımız hash fonksiyonu ve open hashing (separate chaining) ile çalışan hash tablosu.
// Tablo bir ters indeks (inverted index) olarak kullanılır: anahtar bir kelime, değer o kelimenin geçtiği cümlelerin listesi.

#ifndef HASHING_H
#define HASHING_H

#include <cstdint>
#include <list>
#include <string>
#include <vector>

// Normalleştirilmiş bir kelimenin hash değerini üretir: h = h * 31 + harf.
std::uint64_t hashWord(const std::string& word);

// n'den büyük ya da eşit en küçük asal sayı (tablo boyu m için)
int nextPrime(int n);

// Bir cümlenin yeri: kaçıncı doküman, o dokümandaki kaçıncı cümle
struct SentenceRef {
    int docIndex;
    int sentenceIndex;
};

// Tablodaki tek bir kayıt: kelime (anahtar) ve geçtiği cümleler
struct HashEntry {
    std::string word;
    std::vector<SentenceRef> refs;
};

// Open hashing: tablonun her hücresi, o hücreye düşen kayıtların bağlı listesinin başıdır.
class HashTable {
public:
    // m hücreli boş bir tablo oluşturur
    explicit HashTable(int tableSize);

    // Kelimeyi bulur, yoksa listenin sonuna ekler; sonra cümleyi kelimenin listesine ekler.
    void insert(const std::string& word, SentenceRef ref);

    // Kelimenin geçtiği cümlelerin listesini döndürür; kelime tabloda yoksa nullptr.
    const std::vector<SentenceRef>* find(const std::string& word) const;

    int keyCount() const { return keys; }          // n: tablodaki farklı kelime sayısı
    int size() const { return (int)cells.size(); } // m: hücre sayısı
    double loadFactor() const { return (double)keys / cells.size(); } // alfa = n / m

private:
    std::vector<std::list<HashEntry>> cells;
    int keys = 0;

    int cellIndex(const std::string& word) const; // h(K) = hashWord(K) mod m
};

#endif
