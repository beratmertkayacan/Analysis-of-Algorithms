// Ölçüm modülünün arayüzü: rapordaki empirical analysis tablosu için iki dedektörün sürelerini ölçer.

#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <vector>

#include "text_processing.h"

// Farklı doküman sayılarında brute force ve verimli dedektörü çalıştırır,
// ortalama süreleri (ms) tablo halinde yazdırır.
void runBenchmark(const std::vector<Sentence>& mainSentences, const std::vector<Document>& docs);

#endif
