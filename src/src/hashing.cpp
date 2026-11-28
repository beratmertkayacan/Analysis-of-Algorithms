// Hash modülünün gövdesi: kelime için hash değeri üreten fonksiyon ve open hashing tablosunun işlemleri.
// Space and Time Tradeoffs slaytlarındaki yöntem: h(K) mod m ile hücre bulunur, çakışan anahtarlar aynı listede tutulur.

#include "hashing.h"

using namespace std;

uint64_t hashWord(const string& word) {
    uint64_t hash = 0;
    const uint64_t base = 31;

    // Her harf için h = h * 31 + harfin kodu. Böylece "dog" ve "god" farklı değer alır (harf sırası önemli).
    // Sayı 64 biti aşarsa başa sarar; bu hash için sorun değildir.
    for (unsigned char character : word) {
        hash = hash * base + character;
    }
    return hash;
}

int nextPrime(int n) {
    if (n < 2) return 2;
    while (true) {
        bool isPrime = true;
        for (int k = 2; k * k <= n; k++) {
            if (n % k == 0) {
                isPrime = false;
                break;
            }
        }
        if (isPrime) return n;
        n++;
    }
}

HashTable::HashTable(int tableSize) {
    if (tableSize < 1) tableSize = 1;
    cells.resize(tableSize); // m tane boş liste
}

int HashTable::cellIndex(const string& word) const {
    return (int)(hashWord(word) % cells.size());
}

void HashTable::insert(const string& word, SentenceRef ref) {
    list<HashEntry>& chain = cells[cellIndex(word)];

    // Kelime bu hücrenin listesinde var mı?
    for (HashEntry& entry : chain) {
        if (entry.word == word) {
            // Aynı cümlede kelime iki kez geçiyorsa cümleyi ikinci kez ekleme.
            // Cümleler sırayla eklendiği için tekrar varsa listenin son elemanıdır.
            const SentenceRef& last = entry.refs.back();
            if (last.docIndex == ref.docIndex && last.sentenceIndex == ref.sentenceIndex) return;
            entry.refs.push_back(ref);
            return;
        }
    }

    // Yoksa yeni anahtar olarak listenin sonuna ekle
    HashEntry newEntry;
    newEntry.word = word;
    newEntry.refs.push_back(ref);
    chain.push_back(newEntry);
    keys++;
}

const vector<SentenceRef>* HashTable::find(const string& word) const {
    const list<HashEntry>& chain = cells[cellIndex(word)];
    for (const HashEntry& entry : chain) {
        if (entry.word == word)
          return &entry.refs; // başarılı arama
    }
    return nullptr; // başarısız arama: liste bitti, kelime yok
}
