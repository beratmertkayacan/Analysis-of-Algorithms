// Brute force dedektörünün arayüzü.

#ifndef BRUTE_FORCE_H
#define BRUTE_FORCE_H

#include "text_processing.h"

struct SentenceMatch {
    std::size_t mainIndex;
    std::size_t documentIndex;
    double score;
};

struct DetectionResult {
    std::string documentName;
    double similarity = 0.0; // Yüzde: eşleşen ana cümle sayısı / tüm ana cümleler.
    std::vector<SentenceMatch> matches; // Her ana cümle için en iyi eşleşme.
};

// Sonuçlar girişteki doküman sırasındadır. Hiçbir cümle çifti atlanmaz.
std::vector<DetectionResult> detectBruteForce(
    const std::vector<Sentence>& mainSentences,
    const std::vector<Document>& documents);

#endif

