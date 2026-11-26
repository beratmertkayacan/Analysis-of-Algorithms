// Ölçüm modülü: girdi boyutunu (doküman sayısını) artırarak iki dedektörün süresini ölçer.
// Tek bir ölçüm gürültülü olabileceği için her boyut birkaç kez çalıştırılır ve ortalaması alınır.

#include "benchmark.h"

#include <chrono>
#include <iomanip>
#include <iostream>

#include "brute_force.h"
#include "efficient_detector.h"

const int REPEAT_COUNT = 5;

// Verilen dedektörü REPEAT_COUNT kez çalıştırır, ortalama süreyi ms olarak döndürür.
// Son çalıştırmanın sonucu "lastResults" içine yazılır (iki dedektörün aynı sonucu verdiğini kontrol etmek için).
static double averageTime(bool useBruteForce,
                          const std::vector<Sentence>& mainSentences,
                          const std::vector<Document>& docs,
                          std::vector<DetectionResult>& lastResults) {
    double totalMs = 0.0;
    for (int r = 0; r < REPEAT_COUNT; r++) {
        auto start = std::chrono::steady_clock::now();
        if (useBruteForce) {
            lastResults = detectBruteForce(mainSentences, docs);
        } else {
            lastResults = detectEfficient(mainSentences, docs);
        }
        auto end = std::chrono::steady_clock::now();
        totalMs += std::chrono::duration<double, std::milli>(end - start).count();
    }
    return totalMs / REPEAT_COUNT;
}

// İki sonuç listesi aynı eşleşmeleri mi içeriyor?
static bool sameResults(const std::vector<DetectionResult>& a, const std::vector<DetectionResult>& b) {
    if (a.size() != b.size()) return false;
    for (int d = 0; d < (int)a.size(); d++) {
        if (a[d].matches.size() != b[d].matches.size()) return false;
        for (int k = 0; k < (int)a[d].matches.size(); k++) {
            if (a[d].matches[k].mainIndex != b[d].matches[k].mainIndex) return false;
            if (a[d].matches[k].documentIndex != b[d].matches[k].documentIndex) return false;
        }
    }
    return true;
}

void runBenchmark(const std::vector<Sentence>& mainSentences, const std::vector<Document>& docs) {
    int n = (int)docs.size();
    if (n == 0) {
        std::cout << "No documents to measure.\n";
        return;
    }

    // Doküman sayıları: n/5, 2n/5, ..., n ve daha büyük girdiler için 2n ve 4n.
    // n'den büyük boyutlarda aynı dokümanlar tekrar kullanılır (süre ölçümü için yeterli).
    std::vector<int> sizes;
    for (int k = 1; k <= 5; k++) {
        int size = n * k / 5;
        if (size < 1) size = 1;
        if (sizes.empty() || sizes.back() != size) sizes.push_back(size);
    }
    sizes.push_back(2 * n);
    sizes.push_back(4 * n);

    std::cout << "Each value is the average of " << REPEAT_COUNT << " runs.\n";
    std::cout << "documents  sentences  brute_force_ms  efficient_ms  speedup  same_result\n";
    std::cout << std::fixed;

    for (int size : sizes) {
        std::vector<Document> subset;
        int sentenceCount = 0;
        for (int k = 0; k < size; k++) {
            subset.push_back(docs[k % n]);
            sentenceCount += (int)docs[k % n].sentences.size();
        }

        std::vector<DetectionResult> bruteResults;
        std::vector<DetectionResult> efficientResults;
        double bruteMs = averageTime(true, mainSentences, subset, bruteResults);
        double efficientMs = averageTime(false, mainSentences, subset, efficientResults);

        std::cout << std::setw(9) << size
                  << std::setw(11) << sentenceCount
                  << std::setw(16) << std::setprecision(2) << bruteMs
                  << std::setw(14) << efficientMs
                  << std::setw(8) << std::setprecision(1) << bruteMs / efficientMs << "x"
                  << std::setw(13) << (sameResults(bruteResults, efficientResults) ? "yes" : "NO")
                  << "\n";
    }
}
