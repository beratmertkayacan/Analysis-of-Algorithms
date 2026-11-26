// Çıktı modülünün arayüzü.

#ifndef OUTPUT_PRINTER_H
#define OUTPUT_PRINTER_H

#include <string>
#include <vector>

#include "detection_result.h"
#include "text_processing.h"

// Dokümanları benzerliğe göre sıralar ve her biri için en fazla 5 cümle çiftini yazdırır.
// Sıralama sonuçların kopyası üzerinde yapılır, bu yüzden results değer olarak alınır.
// En sonda hangi modun çalıştığını ve karşılaştırma süresini yazar.
void printResults(std::vector<DetectionResult> results,
                  const std::vector<Sentence>& mainSentences,
                  const std::vector<Document>& docs,
                  const std::string& modeName,
                  double elapsedMs);

#endif
