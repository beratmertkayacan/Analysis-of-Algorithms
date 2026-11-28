// Hash modülünün arayüzü: kendi yazdığımız hash fonksiyonu ve open hashing (separate chaining) ile çalışan hash tablosu.
// Tablo bir ters indeks (inverted index) olarak kullanılır: anahtar bir kelime, değer o kelimenin geçtiği cümlelerin listesi.

#ifndef HASHING_H
#define HASHING_H

#include <cstdint>
#include <list>
#include <string>
#include <vector>

using namespace std;

// Normalleştirilmiş bir kelimenin hash değerini üretir: h = h * 31 + harf.
uint64_t hashWord(const string& word);

// n'den büyük ya da eşit en küçük asal sayı (tablo boyu m için)
int nextPrime(int n);

// Bir cümlenin yeri: kaçıncı doküman, o dokümandaki kaçıncı cümle
struct SentenceRef {
    int docIndex;
    int sentenceIndex;
};

// Tablodaki tek bir kayıt: kelime (anahtar) ve geçtiği cümleler
struct HashEntry {
    string word;
    vector<SentenceRef> refs;
};

// Open hashing: tablonun her hücresi, o hücreye düşen kayıtların bağlı listesinin başıdır.
class HashTable {
public:
    // m hücreli boş bir tablo oluşturur
    explicit HashTable(int tableSize);

    // Kelimeyi bulur, yoksa listenin sonuna ekler; sonra cümleyi kelimenin listesine ekler.
    void insert(const string& word, SentenceRef ref);

    // Kelimenin geçtiği cümlelerin listesini döndürür; kelime tabloda yoksa nullptr.
    const vector<SentenceRef>* find(const string& word) const;

    int keyCount() const { return keys; }          // n: tablodaki farklı kelime sayısı
    int size() const { return (int)cells.size(); } // m: hücre sayısı
    double loadFactor() const { return (double)keys / cells.size(); } // alfa = n / m

private:
    vector<list<HashEntry>> cells;
    int keys = 0;

    int cellIndex(const string& word) const; // h(K) = hashWord(K) mod m
};

#endif
