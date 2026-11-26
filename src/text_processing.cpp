// Metin işleme modülünün gövdesi: metni cümlelere böler, küçük harfe çevirir, noktalamayı temizler, kelimelere ayırır.

#include "text_processing.h"

#include <cctype>

// Boşluk sayılan karakterler: boşluk, satır sonu, tab
static bool isSpace(char c) {
    return c == ' ' || c == '\n' || c == '\r' || c == '\t';
}

// Cümleyi bitirebilecek noktalama işaretleri
static bool isSentenceEnd(char c) {
    return c == '.' || c == '?' || c == '!';
}

// "current" o ana kadar biriken cümle, son karakteri nokta.
// Noktadan önceki kelime bir kısaltmaysa (Mr, Mrs, Dr, St ya da tek harf) true döner.
static bool isAbbreviation(const std::string& current) {
    int end = (int)current.size() - 2; // noktadan bir önceki karakter
    int start = end;
    while (start >= 0 && std::isalpha((unsigned char)current[start])) {
        start--; // kelimenin başına kadar geri git
    }

    std::string word;
    for (int k = start + 1; k <= end; k++) {
        word += (char)std::tolower((unsigned char)current[k]);
    }

    if (word.size() == 1) return true; // "S." ya da "B." gibi baş harfler
    return word == "mr" || word == "mrs" || word == "dr" || word == "st";
}

// "pos" konumundan itibaren satırın geri kalanı boş mu (sadece boşluk ya da \r var, sonra yeni satır)?
// Bir satır sonundan hemen sonra çağrılır; true dönerse metinde boş bir satır, yani paragraf sonu vardır.
static bool isBlankLineAfter(const std::string& text, size_t pos) {
    while (pos < text.size() && (text[pos] == ' ' || text[pos] == '\t' || text[pos] == '\r')) pos++;
    return pos < text.size() && text[pos] == '\n';
}

std::vector<std::string> splitSentences(const std::string& text) {
    std::vector<std::string> sentences;
    std::string current;
    size_t n = text.size();

    for (size_t i = 0; i < n; i++) {
        char c = text[i];

        // Art arda gelen boşluk ve satır sonlarını tek boşluğa indir
        if (isSpace(c)) {
            if (!current.empty() && current.back() != ' ') current += ' ';

            // Boş satır paragrafın bittiğini gösterir. Cümle bir paragraftan diğerine devam etmez,
            // bu yüzden "aşağıdaki gibidir:" ile biten bir paragraftan sonra yeni cümle başlar.
            if (c == '\n' && isBlankLineAfter(text, i + 1)) {
                while (!current.empty() && current.back() == ' ') current.pop_back();
                if (!current.empty()) sentences.push_back(current);
                current.clear();
            }
            continue;
        }

        current += c;
        if (!isSentenceEnd(c)) continue;

        // Noktadan hemen sonra tırnak varsa onu da cümleye kat:  ."
        size_t next = i + 1;
        if (next < n && (text[next] == '"' || text[next] == '\'')) {
            current += text[next];
            i++;
            next++;
        }

        // Cümle sonu sayılması için arkasından boşluk gelmeli ya da metin bitmeli.
        // "1.5" gibi sayılardaki nokta bu yüzden cümleyi bitirmez.
        bool atBoundary = (next >= n) || isSpace(text[next]);
        if (!atBoundary) continue;

        // "Mr. Blair" gibi kısaltmalar cümleyi bitirmez
        if (c == '.' && current.back() == '.' && isAbbreviation(current)) continue;

        sentences.push_back(current);
        current.clear();
    }

    // Metin noktalamasız bittiyse kalan kısmı da cümle say
    while (!current.empty() && current.back() == ' ') current.pop_back();
    if (!current.empty()) sentences.push_back(current);

    return sentences;
}

std::vector<std::string> normalizeWords(const std::string& sentence) {
    std::vector<std::string> words;
    std::string word;

    for (char c : sentence) {
        unsigned char u = (unsigned char)c;
        if (std::isalnum(u)) {
            word += (char)std::tolower(u); // harf ya da rakamsa küçültüp ekle
        } else if (!word.empty()) {
            words.push_back(word); // diğer her karakter kelimeyi bitirir
            word.clear();
        }
    }
    if (!word.empty()) words.push_back(word);

    return words;
}

std::vector<Sentence> processText(const std::string& text) {
    std::vector<Sentence> result;
    for (const std::string& s : splitSentences(text)) {
        Sentence sentence;
        sentence.original = s;
        sentence.words = normalizeWords(s);
        if (!sentence.words.empty()) result.push_back(sentence); // boş cümleleri alma
    }
    return result;
}
