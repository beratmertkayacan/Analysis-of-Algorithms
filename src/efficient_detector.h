// Verimli dedektörün arayüzü.

#ifndef EFFICIENT_DETECTOR_H
#define EFFICIENT_DETECTOR_H

#include <vector>

#include "detection_result.h"
#include "text_processing.h"

using namespace std;

// Brute force ile aynı sonucu verir, ama her main cümlesini sadece ortak kelimesi yeterli olan
// "aday" cümlelerle karşılaştırır. Adaylar hash tablosu ile kurulan ters indeksten bulunur.
vector<DetectionResult> detectEfficient(const vector<Sentence>& mainSentences,
                                             const vector<Document>& documents);

#endif
