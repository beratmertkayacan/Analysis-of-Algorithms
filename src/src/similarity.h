// Eşleşme kuralının arayüzü: iki cümlenin kopya sayılıp sayılmayacağına karar veren fonksiyonun bildirimi.

#ifndef SIMILARITY_H
#define SIMILARITY_H

#include "text_processing.h"

using namespace std;

// Skoru bu değer ya da üstü olan iki cümle eşleşmiş (kopya) sayılır.
// En kısa cümle 13 kelime; iki düzenlemede skor en az 1 - 2/13 = 0.85 olur, yani eşiğin üstünde kalır.
const double MATCH_THRESHOLD = 0.80;

// İki cümlenin benzerlik skorunu döndürür: 1 - (kelime düzeyinde edit distance / uzun cümlenin kelime sayısı).
// Ekleme, silme, değiştirme ve yan yana iki kelimenin yer değiştirmesi birer işlem sayılır.
double sentenceSimilarity(const Sentence& a, const Sentence& b);

#endif
