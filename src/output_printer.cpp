// Çıktı modülü: dokümanları benzerliğe göre sıralar ve hocanın istediği formatta en fazla 5 cümle çiftini yazdırır.

#include "output_printer.h"

#include <algorithm>
#include <iomanip>
#include <iostream>

const int MAX_PAIRS_TO_SHOW = 5;

// Yüzdesi büyük olan önce gelir
static bool higherSimilarity(const DetectionResult& a, const DetectionResult& b) {
    return a.similarity > b.similarity;
}

// Skoru büyük olan çift önce gelir (önce birebir kopyalar, sonra düzenlenmiş olanlar)
static bool higherScore(const SentenceMatch& a, const SentenceMatch& b) {
    return a.score > b.score;
}

void printResults(std::vector<DetectionResult> results,
                  const std::vector<Sentence>& mainSentences,
                  const std::vector<Document>& docs,
                  const std::string& modeName,
                  double elapsedMs) {
    // stable_sort: yüzdesi eşit olanlar (örneğin %0 olanlar) dosya sırasını korur
    std::stable_sort(results.begin(), results.end(), higherSimilarity);

    std::cout << std::fixed << std::setprecision(1);

    for (int rank = 0; rank < (int)results.size(); rank++) {
        DetectionResult& result = results[rank];

        // Eşleşen cümlelerin metnine ulaşmak için dokümanı adıyla bul
        const Document* source = nullptr;
        for (const Document& doc : docs) {
            if (doc.name == result.documentName) {
                source = &doc;
                break;
            }
        }
        if (source == nullptr) continue; // olmaması gerekir, yine de güvenlik için

        std::cout << rank + 1 << ") " << result.documentName
                  << "   similarity " << result.similarity << "%   ("
                  << result.matches.size() << " of " << mainSentences.size() << " sentences)\n";

        std::stable_sort(result.matches.begin(), result.matches.end(), higherScore);

        for (int k = 0; k < (int)result.matches.size() && k < MAX_PAIRS_TO_SHOW; k++) {
            const SentenceMatch& match = result.matches[k];
            std::cout << "   \"" << mainSentences[match.mainIndex].original << "\"\n"
                      << "   \"" << source->sentences[match.documentIndex].original << "\"\n";
        }
        if ((int)result.matches.size() > MAX_PAIRS_TO_SHOW) {
            std::cout << "   ... and " << result.matches.size() - MAX_PAIRS_TO_SHOW << " more pairs\n";
        }
    }

    std::cout << "\nMode: " << modeName << "   detection time: "
              << std::setprecision(3) << elapsedMs << " ms\n";
}
