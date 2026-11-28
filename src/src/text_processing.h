// Metin işleme modülünün arayüzü: cümle bölme, normalleştirme ve kelimelere ayırma fonksiyonlarının bildirimleri.

#ifndef TEXT_PROCESSING_H
#define TEXT_PROCESSING_H

#include <string>
#include <vector>

using namespace std;

// Tek bir cümle: hem orijinal hali hem karşılaştırma için hazırlanmış kelimeleri
struct Sentence {
    string original; // çıktıda yazdırılacak hali
    vector<string> words; // küçük harf, noktalamasız kelimeler
};

// İşlenmiş bir doküman: adı ve cümleleri
struct Document {
    string name;
    vector<Sentence> sentences;
};

// Metni cümlelere böler. Her cümle orijinal haliyle döner (boşluklar tek boşluğa indirilmiş).
vector<string> splitSentences(const string& text);

// Bir cümleyi küçük harfli, noktalamasız kelimelere ayırır.
vector<string> normalizeWords(const string& sentence);

// İkisini birleştirir: metni cümlelere böler ve her cümlenin kelimelerini hazırlar.
vector<Sentence> processText(const string& text);

#endif
