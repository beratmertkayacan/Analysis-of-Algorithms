// Ölçüm modülü: girdi boyutunu (doküman sayısını) artırarak iki dedektörün süresini ölçer.
// Tek bir ölçüm gürültülü olabileceği için her boyut birkaç kez çalıştırılır ve ortalaması alınır.

#include "benchmark.h"

#include <chrono>
#include <iomanip>
#include <iostream>

#include "brute_force.h"
#include "efficient_detector.h"

using namespace std;

const int REPEAT_COUNT = 5;

// Verilen dedektörü REPEAT_COUNT kez çalıştırır, ortalama süreyi ms olarak döndürür.
// Son çalıştırmanın sonucu "lastResults" içine yazılır (iki dedektörün aynı sonucu verdiğini kontrol etmek için).
static double averageTime(bool useBruteForce,
                          const vector<Sentence>& mainSentences,
                          const vector<Document>& docs,
                          vector<DetectionResult>& lastResults) {
    double totalMs = 0.0;
    for (int r = 0; r < REPEAT_COUNT; r++) {
        auto start = chrono::steady_clock::now();
        if (useBruteForce) {
            lastResults = detectBruteForce(mainSentences, docs);
        } else {
            lastResults = detectEfficient(mainSentences, docs);
        }
        auto end = chrono::steady_clock::now();
        totalMs += chrono::duration<double, milli>(end - start).count();
    }
    return totalMs / REPEAT_COUNT;
}

// İki sonuç listesi aynı eşleşmeleri mi içeriyor?
static bool sameResults(const vector<DetectionResult>& a, const vector<DetectionResult>& b) {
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

void runBenchmark(const vector<Sentence>& mainSentences, const vector<Document>& docs) {
    int n = (int)docs.size();
    if (n == 0) {
        cout << "No documents to measure.\n";
        return;
    }

    // Doküman sayıları: n/5, 2n/5, ..., n ve daha büyük girdiler için 2n ve 4n.
    // n'den büyük boyutlarda aynı dokümanlar tekrar kullanılır (süre ölçümü için yeterli).
    vector<int> sizes;
    for (int k = 1; k <= 5; k++) {
        int size = n * k / 5;
        if (size < 1) size = 1;
        if (sizes.empty() || sizes.back() != size) sizes.push_back(size);
    }
    sizes.push_back(2 * n);
    sizes.push_back(4 * n);

    cout << "Each value is the average of " << REPEAT_COUNT << " runs.\n";
    cout << "documents  sentences  brute_force_ms  efficient_ms  speedup  same_result\n";
    cout << fixed;

    for (int size : sizes) {
        vector<Document> subset;
        int sentenceCount = 0;
        for (int k = 0; k < size; k++) {
            subset.push_back(docs[k % n]);
            sentenceCount += (int)docs[k % n].sentences.size();
        }

        vector<DetectionResult> bruteResults;
        vector<DetectionResult> efficientResults;
        double bruteMs = averageTime(true, mainSentences, subset, bruteResults);
        double efficientMs = averageTime(false, mainSentences, subset, efficientResults);

        cout << setw(9) << size
                  << setw(11) << sentenceCount
                  << setw(16) << setprecision(2) << bruteMs
                  << setw(14) << efficientMs
                  << setw(8) << setprecision(1) << bruteMs / efficientMs << "x"
                  << setw(13) << (sameResults(bruteResults, efficientResults) ? "yes" : "NO")
                  << "\n";
    }
}
