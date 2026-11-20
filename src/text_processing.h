// Metin işleme modülünün arayüzü: cümle bölme, normalleştirme ve kelimelere ayırma fonksiyonlarının bildirimleri.

#ifndef TEXT_PROCESSING_H
#define TEXT_PROCESSING_H

#include <string>
#include <vector>

// Tek bir cümle: hem orijinal hali hem karşılaştırma için hazırlanmış kelimeleri
struct Sentence {
    std::string original; // çıktıda yazdırılacak hali
    std::vector<std::string> words; // küçük harf, noktalamasız kelimeler
};

// İşlenmiş bir doküman: adı ve cümleleri
struct Document {
    std::string name;
    std::vector<Sentence> sentences;
};

// Metni cümlelere böler. Her cümle orijinal haliyle döner (boşluklar tek boşluğa indirilmiş).
std::vector<std::string> splitSentences(const std::string& text);

// Bir cümleyi küçük harfli, noktalamasız kelimelere ayırır.
std::vector<std::string> normalizeWords(const std::string& sentence);

// İkisini birleştirir: metni cümlelere böler ve her cümlenin kelimelerini hazırlar.
std::vector<Sentence> processText(const std::string& text);

#endif
