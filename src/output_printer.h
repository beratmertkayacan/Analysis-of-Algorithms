// Çıktı modülünün arayüzü.
#ifndef OUTPUT_PRINTER_H
#define OUTPUT_PRINTER_H

#include "brute_force.h"

// Sonuçları sıralayıp en fazla 5 cümle çiftini ve hesaplama süresini yazdırır.
// Sıralama için sonuçların kopyası kullanılır.
void printResults(std::vector<DetectionResult> results,
                  const std::vector<Sentence>& mainSentences,
                  const std::vector<Document>& docs,
                  double elapsedMs);

#endif
