// Çıktı modülü: dokümanları benzerliğe göre sıralar ve hocanın istediği formatta en fazla 5 cümle çiftini yazdırır.
#include "output_printer.h"

#include <algorithm>
#include <iomanip>
#include <iostream>

void printResults(std::vector<DetectionResult> results,
                  const std::vector<Sentence>& mainSentences,
                  const std::vector<Document>& docs,
                  double elapsedMs) {
    // Eşit yüzdelerde dosya yükleme sırasını koru.
    std::stable_sort(results.begin(), results.end(),
        [](const DetectionResult& a, const DetectionResult& b) {
            return a.similarity > b.similarity;
        });
    std::cout << std::fixed << std::setprecision(1);
    for (std::size_t rank = 0; rank < results.size(); ++rank) {
        auto& result = results[rank];
        std::stable_sort(result.matches.begin(), result.matches.end(),
            [](const SentenceMatch& a, const SentenceMatch& b) {
                return a.score > b.score;
            });
        std::cout << rank + 1 << ") " << result.documentName
                  << "   similarity " << result.similarity << "%   ("
                  << result.matches.size() << " of " << mainSentences.size()
                  << " sentences)\n";
        const Document* source = nullptr;
        for (const auto& doc : docs) {
            if (doc.name == result.documentName) {
                source = &doc;
                break;
            }
        }
        for (std::size_t k = 0; source && k < result.matches.size() && k < 5; ++k) {
            const auto& match = result.matches[k];
            std::cout << "   \"" << mainSentences[match.mainIndex].original << "\"\n"
                      << "   \"" << source->sentences[match.documentIndex].original << "\"\n";
        }
        if (result.matches.size() > 5) {
            std::cout << "   ... and " << result.matches.size() - 5 << " more pairs\n";
        }
    }
    std::cout << "\nBrute force süresi: " << std::setprecision(3)
              << elapsedMs << " ms\n";
}
// Hash modülünün gövdesi: kelime ya da kelime grubu için hash değeri üreten fonksiyonlar.
