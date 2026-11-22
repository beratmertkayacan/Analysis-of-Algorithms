#ifndef SIMILARITY_H
#define SIMILARITY_H

#include "text_processing.h"

// 1 - (kelime düzenleme mesafesi / uzun cümlenin kelime sayısı).
// Ekleme, silme ve değiştirme birer işlem sayılır.
// Boş cümleler eşleşmez. Eşleşme eşiği 0.80'dir.
constexpr double MATCH_THRESHOLD = 0.80;
double sentenceSimilarity(const Sentence& a, const Sentence& b);

#endif
// Eşleşme kuralının arayüzü: iki cümlenin kopya sayılıp sayılmayacağına karar veren fonksiyonun bildirimi.
