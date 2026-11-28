// Brute force dedektörünün arayüzü.

#ifndef BRUTE_FORCE_H
#define BRUTE_FORCE_H

#include <vector>

#include "detection_result.h"
#include "text_processing.h"

using namespace std;

// main_doc içindeki her cümleyi her dokümandaki her cümleyle karşılaştırır.
// Sonuçlar dokümanların yüklenme sırasındadır (sıralama output_printer'da yapılır).
vector<DetectionResult> detectBruteForce(
    const vector<Sentence>& mainSentences,
    const vector<Document>& documents
);

#endif
