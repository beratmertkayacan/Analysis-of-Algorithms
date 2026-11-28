#include "output_printer.h"

#include <algorithm>
#include <cstddef>
#include <iomanip>
#include <iostream>

using namespace std;

const size_t MAX_PAIRS_TO_SHOW = 5;

static bool higherSimilarity(const DetectionResult& a, const DetectionResult& b) {
    return a.similarity > b.similarity;
}

static bool higherScore(const SentenceMatch& a, const SentenceMatch& b) {
    return a.score > b.score;
}

void printResults(vector<DetectionResult> results,
                  const vector<Sentence>& mainSentences,
                  const vector<Document>& docs,
                  const string& modeName,
                  double elapsedMs) {
    // Benzerlikler eşitse dokümanların giriş sırası korunur.
    stable_sort(results.begin(), results.end(), higherSimilarity);

    cout << fixed << setprecision(1);

    for (size_t rank = 0; rank < results.size(); ++rank) {
        DetectionResult& result = results[rank];

        const Document* source = nullptr;
        for (const Document& doc : docs) {
            if (doc.name == result.documentName) {
                source = &doc;
                break;
            }
        }

        if (source == nullptr) {
            continue;
        }

        const size_t matchCount = result.matches.size();
        cout << rank + 1 << ") " << result.documentName
             << "   similarity " << result.similarity << "%   ("
             << matchCount << " of " << mainSentences.size() << " sentences)\n";

        stable_sort(result.matches.begin(), result.matches.end(), higherScore);

        const size_t shownCount = min(matchCount, MAX_PAIRS_TO_SHOW);
        for (size_t k = 0; k < shownCount; ++k) {
            const SentenceMatch& match = result.matches[k];
            cout << "   \"" << mainSentences[match.mainIndex].original << "\"\n"
                 << "   \"" << source->sentences[match.documentIndex].original << "\"\n";
        }

        if (matchCount > shownCount) {
            cout << "   ... and " << matchCount - shownCount << " more pairs\n";
        }
    }

    cout << "\nMode: " << modeName << "   detection time: "
         << setprecision(3) << elapsedMs << " ms\n";
}