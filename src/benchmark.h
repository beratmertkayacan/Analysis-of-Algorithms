// Ölçüm modülünün arayüzü: rapordaki empirical analysis tablosu için iki dedektörün sürelerini ölçer.

#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <vector>

#include "text_processing.h"

using namespace std;

// Farklı doküman sayılarında brute force ve verimli dedektörü çalıştırır,
// ortalama süreleri (ms) tablo halinde yazdırır.
void runBenchmark(const vector<Sentence>& mainSentences, const vector<Document>& docs);

#endif
