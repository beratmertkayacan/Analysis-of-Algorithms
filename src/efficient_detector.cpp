// Verimli dedektör: dokümanları önce indeksler, her cümle için sadece aday cümleleri bulup ayrıntılı kontrolü onlara yapar.
//
// Fikir (space for time tradeoff): önce ekstra bellek harcayıp bir ters indeks kurarız.
//   İndekste her kelimenin karşısında o kelimenin geçtiği cümleler tutulur (kendi hash tablomuz).
// Sonra her main cümlesi için sadece onunla kelime paylaşan cümlelere bakarız.
// Kopya bir cümle (birebir ya da 1-2 kelime düzenlenmiş) main cümlesinin kelimelerinin çoğunu içerir,
// alakasız cümleler ise birkaç kelimeden fazlasını paylaşmaz. Pahalı edit distance sadece adaylara uygulanır.

#include "efficient_detector.h"

#include <algorithm>

#include "hashing.h"
#include "similarity.h"

// Bir cümlenin aday sayılması için main cümlesinin farklı kelimelerinin en az yarısını içermesi gerekir.
// Eşleşme eşiği 0.80 olduğu için gerçek bir kopya bu sınırın çok üstünde kalır.
static int minSharedWords(int distinctWordCount) {
    return (distinctWordCount + 1) / 2;
}

// Cümledeki kelimelerin tekrarsız listesi ("the" iki kez geçse de bir kez sayılsın diye)
static std::vector<std::string> distinctWords(const Sentence& sentence) {
    std::vector<std::string> words = sentence.words;
    std::sort(words.begin(), words.end()); // aynı kelimeler yan yana gelir

    std::vector<std::string> result;
    for (int k = 0; k < (int)words.size(); k++) {
        if (k == 0 || words[k] != words[k - 1]) result.push_back(words[k]);
    }
    return result;
}

std::vector<DetectionResult> detectEfficient(const std::vector<Sentence>& mainSentences,
                                             const std::vector<Document>& documents) {
    int docCount = (int)documents.size();

    // 1) Ters indeksi kur: her kelime için geçtiği cümlelerin listesi
    // Tablo boyu m: toplam kelime sayısının 1/10'undan büyük ilk asal sayı.
    // Örnek sette 75.868 kelime var ama sadece 6.788'i farklı; m = 7.591 olur ve alfa = n/m yaklaşık 0.9.
    // Slayttaki gibi alfa 1'e yakın: listeler kısa kalır, tablo da gereksiz büyük olmaz.
    int totalWords = 0;
    for (const Document& document : documents) {
        for (const Sentence& sentence : document.sentences) totalWords += (int)sentence.words.size();
    }
    HashTable index(nextPrime(totalWords / 10 + 1));

    for (int d = 0; d < docCount; d++) {
        for (int s = 0; s < (int)documents[d].sentences.size(); s++) {
            for (const std::string& word : documents[d].sentences[s].words) {
                index.insert(word, {d, s});
            }
        }
    }

    // shared[d][s] = şu anki main cümlesiyle, d. dokümanın s. cümlesinin ortak kelime sayısı
    std::vector<std::vector<int>> shared(docCount);
    for (int d = 0; d < docCount; d++) shared[d].assign(documents[d].sentences.size(), 0);

    std::vector<DetectionResult> results(docCount);
    for (int d = 0; d < docCount; d++) results[d].documentName = documents[d].name;

    // 2) Her main cümlesi için adayları bul, sadece onları karşılaştır
    for (int i = 0; i < (int)mainSentences.size(); i++) {
        std::vector<std::string> words = distinctWords(mainSentences[i]);

        // Kelimelerin indeksteki listelerini gez, ortak kelime sayılarını artır
        std::vector<SentenceRef> touched; // sayacı 0'dan büyük olan cümleler
        for (const std::string& word : words) {
            const std::vector<SentenceRef>* refs = index.find(word);
            if (refs == nullptr) continue; // bu kelime hiçbir dokümanda yok

            for (const SentenceRef& ref : *refs) {
                if (shared[ref.docIndex][ref.sentenceIndex] == 0) touched.push_back(ref);
                shared[ref.docIndex][ref.sentenceIndex]++;
            }
        }

        // Her doküman için en iyi adayı bul (brute force ile aynı kural)
        std::vector<double> bestScore(docCount, 0.0);
        std::vector<int> bestIndex(docCount, -1);
        int needed = minSharedWords((int)words.size());

        for (const SentenceRef& ref : touched) {
            int d = ref.docIndex;
            int s = ref.sentenceIndex;
            if (shared[d][s] >= needed) {
                double score = sentenceSimilarity(mainSentences[i], documents[d].sentences[s]);
                // Eşit skorda brute force gibi dokümanda önce gelen cümleyi seç
                if (score > bestScore[d] || (score == bestScore[d] && bestIndex[d] != -1 && s < bestIndex[d])) {
                    bestScore[d] = score;
                    bestIndex[d] = s;
                }
            }
            shared[d][s] = 0; // bir sonraki main cümlesi için sayacı sıfırla
        }

        for (int d = 0; d < docCount; d++) {
            if (bestIndex[d] != -1 && bestScore[d] >= MATCH_THRESHOLD) {
                results[d].matches.push_back({i, bestIndex[d], bestScore[d]});
            }
        }
    }

    // 3) Her doküman için benzerlik yüzdesini hesapla
    for (int d = 0; d < docCount; d++) {
        if (!mainSentences.empty()) {
            results[d].similarity = 100.0 * results[d].matches.size() / mainSentences.size();
        }
    }
    return results;
}
