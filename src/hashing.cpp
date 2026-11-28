#include "hashing.h"

using namespace std;

uint64_t hashWord(const string& word) {
    uint64_t hash = 0;
    const uint64_t base = 31;
    for (unsigned char character : word) {
        hash = hash * base + character;
    }
    return hash;
}

int nextPrime(int n) {
    if (n < 2) {
        return 2;
    }
    while (true) {
        bool isPrime = true;        
        for (int k = 2; k * k <= n; k++) {
            if (n % k == 0) {
                isPrime = false;
                break;
            }
        }
        if (isPrime) {
            return n;
        }
        n++;
    }
}

HashTable::HashTable(int tableSize) {
    if (tableSize < 1) {
        tableSize = 1;
    }
    cells.resize(tableSize);
}

int HashTable::cellIndex(const string& word) const {
    return static_cast<int>(hashWord(word) % cells.size());
}

void HashTable::insert(const string& word, SentenceRef ref) {
    auto& chain = cells[cellIndex(word)];

    for (auto& entry : chain) {
        if (entry.word != word) {
            continue;
        }

        // Cümleleri sırayla işlediğimiz için tekrar varsa son kayıtta olur.
        const auto& last = entry.refs.back();
        if (last.docIndex == ref.docIndex &&
            last.sentenceIndex == ref.sentenceIndex) {
            return;
        }

        entry.refs.push_back(ref);
        return;
    }

    HashEntry newEntry;
    newEntry.word = word;
    newEntry.refs.push_back(ref);
    chain.push_back(newEntry);
    keys++;
}

const vector<SentenceRef>* HashTable::find(const string& word) const {
    const list<HashEntry>& chain = cells[cellIndex(word)];

    for (const HashEntry& entry : chain) {
        if (entry.word == word) {
            return &entry.refs;
        }
    }

    return nullptr;
}