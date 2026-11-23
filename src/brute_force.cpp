#include "brute_force.h"
#include "similarity.h"

std::vector<DetectionResult> detectBruteForce(
    const std::vector<Sentence>& mainSentences,
    const std::vector<Document>& documents) {
    std::vector<DetectionResult> results;
    for (const Document& document : documents) {
        DetectionResult result;
        result.documentName = document.name;
        for (std::size_t i = 0; i < mainSentences.size(); ++i) {
            double bestScore = 0.0;
            std::size_t bestIndex = 0;
            for (std::size_t j = 0; j < document.sentences.size(); ++j) {
                const double score = sentenceSimilarity(mainSentences[i], document.sentences[j]);
                if (score > bestScore) {
                    bestScore = score;
                    bestIndex = j;
                }
            }
            if (bestScore >= MATCH_THRESHOLD) {
                result.matches.push_back({i, bestIndex, bestScore});
            }
        }
        if (!mainSentences.empty()) {
            result.similarity = 100.0 * result.matches.size() / mainSentences.size();
        }
        results.push_back(result);
    }
    return results;
}
// Brute force dedektörü: main_doc içindeki her cümleyi her dokümandaki her cümleyle karşılaştırır. Hız karşılaştırması için referans versiyon.
