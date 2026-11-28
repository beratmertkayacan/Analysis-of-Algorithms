#include "text_processing.h"

#include <cctype>
#include <cstddef>

using namespace std;

static bool isSpace(char c) {
    return c == ' ' || c == '\n' || c == '\r' || c == '\t';
}

static bool isSentenceEnd(char c) {
    return c == '.' || c == '?' || c == '!';
}

static bool isAbbreviation(const string& current) {
    // Sondaki noktadan önce gelen harfleri bul.
    const size_t end = current.size() - 1;
    size_t start = end;

    while (start > 0 && isalpha(static_cast<unsigned char>(current[start - 1]))) {
        --start;
    }

    string word;
    for (size_t i = start; i < end; ++i) {
        word += static_cast<char>(tolower(static_cast<unsigned char>(current[i])));
    }

    // "S." gibi baş harfler de kısaltma sayılır.
    // "1960's." ve "Whale's." sonundaki s bir baş harf değildir.
    const bool isInitial = word.size() == 1 &&
        (start == 0 || isSpace(current[start - 1]) || current[start - 1] == '.');
    return isInitial || word == "mr" || word == "mrs" ||
           word == "dr" || word == "st";
}

static bool isBlankLineAfter(const string& text, size_t pos) {
    while (pos < text.size() &&
           (text[pos] == ' ' || text[pos] == '\t' || text[pos] == '\r')) {
        ++pos;
    }

    return pos < text.size() && text[pos] == '\n';
}

static void saveSentence(vector<string>& sentences, string& current) {
    while (!current.empty() && current.back() == ' ') {
        current.pop_back();
    }

    if (!current.empty()) {
        sentences.push_back(current);
    }

    current.clear();
}

vector<string> splitSentences(const string& text) {
    vector<string> sentences;
    string current;

    for (size_t i = 0; i < text.size(); ++i) {
        char c = text[i];

        if (isSpace(c)) {
            if (!current.empty() && current.back() != ' ') {
                current += ' ';
            }

            // Boş satır varsa paragraf burada biter.
            if (c == '\n' && isBlankLineAfter(text, i + 1)) {
                saveSentence(sentences, current);
            }
            continue;
        }

        current += c;
        if (!isSentenceEnd(c)) {
            continue;
        }

        // Kapanış tırnağını da cümleye ekle.
        if (i + 1 < text.size() && (text[i + 1] == '"' || text[i + 1] == '\'')) {
            ++i;
            current += text[i];
        }

        // "1.5" gibi ifadelerde noktadan sonra boşluk gelmez.
        if (i + 1 < text.size() && !isSpace(text[i + 1])) {
            continue;
        }

        if (c == '.' && current.back() == '.' && isAbbreviation(current)) {
            continue;
        }

        saveSentence(sentences, current);
    }

    saveSentence(sentences, current);
    return sentences;
}

vector<string> normalizeWords(const string& sentence) {
    vector<string> words;
    string word;

    for (unsigned char c : sentence) {
        if (isalnum(c)) {
            word += static_cast<char>(tolower(c));
        } else if (!word.empty()) {
            words.push_back(word);
            word.clear();
        }
    }

    if (!word.empty()) {
        words.push_back(word);
    }

    return words;
}

vector<Sentence> processText(const string& text) {
    vector<Sentence> result;

    for (const string& original : splitSentences(text)) {
        Sentence sentence;
        sentence.original = original;
        sentence.words = normalizeWords(original);

        if (!sentence.words.empty()) {
            result.push_back(sentence);
        }
    }

    return result;
}
