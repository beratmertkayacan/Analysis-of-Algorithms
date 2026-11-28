#include "brute_force.h"
#include "similarity.h"

using namespace std;

vector<DetectionResult> detectBruteForce(const vector<Sentence>& mainSentences,
                                        const vector<Document>& documents) {
    vector<DetectionResult> results;
    const int mainSentenceCount = static_cast<int>(mainSentences.size());

    for (const Document& document : documents) {
        DetectionResult result;
        result.documentName = document.name;
        const int documentSentenceCount = static_cast<int>(document.sentences.size());

        for (int i = 0; i < mainSentenceCount; ++i) {
            const Sentence& mainSentence = mainSentences[i];
            double bestScore = 0.0;
            int bestIndex = -1;

            for (int j = 0; j < documentSentenceCount; ++j) {
                double score = sentenceSimilarity(mainSentence, document.sentences[j]);
                if (score > bestScore) {
                    bestScore = score;
                    bestIndex = j;
                }
            }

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