// Brute force dedektörü: main_doc içindeki her cümleyi her dokümandaki her cümleyle karşılaştırır.
// Hiçbir çifti atlamaz; verimli versiyonun hızını ölçmek için referans olarak kullanılır.

#include "brute_force.h"

#include "similarity.h"

std::vector<DetectionResult> detectBruteForce(const std::vector<Sentence>& mainSentences,
                                              const std::vector<Document>& documents) {
    std::vector<DetectionResult> results;

    for (int d = 0; d < (int)documents.size(); d++) {
        const Document& document = documents[d];
        DetectionResult result;
        result.documentName = document.name;

        for (int i = 0; i < (int)mainSentences.size(); i++) {
            // Bu main cümlesine dokümandaki en çok benzeyen cümleyi bul
            double bestScore = 0.0;
            int bestIndex = -1;
            for (int j = 0; j < (int)document.sentences.size(); j++) {
                double score = sentenceSimilarity(mainSentences[i], document.sentences[j]);
                if (score > bestScore) {
                    bestScore = score;
                    bestIndex = j;
                }
            }

            // En iyi skor eşiği geçiyorsa bu cümle o dokümandan kopyalanmış sayılır
            if (bestIndex != -1 && bestScore >= MATCH_THRESHOLD) {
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
