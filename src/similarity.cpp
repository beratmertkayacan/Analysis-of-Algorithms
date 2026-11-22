#include "similarity.h"

#include <algorithm>
#include <numeric>
#include <vector>

double sentenceSimilarity(const Sentence& a, const Sentence& b) {
    if (a.words.empty() || b.words.empty()) return 0.0;

    // Levenshtein tablosunun yalnızca önceki ve güncel satırını tut.
    std::vector<std::size_t> previous(b.words.size() + 1);
    std::vector<std::size_t> current(b.words.size() + 1);
    std::iota(previous.begin(), previous.end(), std::size_t{0});
    for (std::size_t i = 1; i <= a.words.size(); ++i) {
        current[0] = i;
        for (std::size_t j = 1; j <= b.words.size(); ++j) {
            const std::size_t cost = a.words[i - 1] == b.words[j - 1] ? 0 : 1;
            current[j] = std::min({previous[j] + 1, current[j - 1] + 1,
                                   previous[j - 1] + cost});
        }
        previous.swap(current);
    }
    return 1.0 - static_cast<double>(previous.back()) /
                     std::max(a.words.size(), b.words.size());
}
// Eşleşme kuralının gövdesi: küçük düzenlemeli kopyaları (ekleme, silme, değiştirme, yer değiştirme) yakalayan kural burada olacak.
