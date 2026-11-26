// Brute force dedektörünün arayüzü.

#ifndef BRUTE_FORCE_H
#define BRUTE_FORCE_H

#include <vector>

#include "detection_result.h"
#include "text_processing.h"

// main_doc içindeki her cümleyi her dokümandaki her cümleyle karşılaştırır.
// Sonuçlar dokümanların yüklenme sırasındadır (sıralama output_printer'da yapılır).
std::vector<DetectionResult> detectBruteForce(const std::vector<Sentence>& mainSentences,
                                              const std::vector<Document>& documents);

#endif
