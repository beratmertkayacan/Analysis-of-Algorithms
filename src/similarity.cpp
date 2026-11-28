// Eşleşme kuralının gövdesi: kelime düzeyinde edit distance (Levenshtein) ile iki cümlenin ne kadar benzediğini hesaplar.
// Dynamic Programming slaytlarındaki (m+1) x (n+1) tablo yöntemi kullanılır; karakter yerine kelimeler karşılaştırılır.

#include "similarity.h"

#include <vector>

using namespace std;

// Üç sayının en küçüğü
static int minOfThree(int x, int y, int z) {
    int smallest = x;
    if (y < smallest) smallest = y;
    if (z < smallest) smallest = z;
    return smallest;
}

double sentenceSimilarity(const Sentence& a, const Sentence& b) {
    int m = (int)a.words.size();
    int n = (int)b.words.size();
    if (m == 0 || n == 0) return 0.0; // boş cümle hiçbir şeyle eşleşmez

    // d[i][j] = a'nın ilk i kelimesini b'nin ilk j kelimesine çevirmek için gereken en az işlem sayısı
    vector<vector<int>> d(m + 1, vector<int>(n + 1, 0));

    // İlk sütun ve ilk satır: boş cümleye ya da boş cümleden dönüşüm
    for (int i = 0; i <= m; i++) d[i][0] = i; // i kelime silinir
    for (int j = 0; j <= n; j++) d[0][j] = j; // j kelime eklenir

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            int cost = (a.words[i - 1] == b.words[j - 1]) ? 0 : 1; // kelimeler aynıysa bedava

            d[i][j] = minOfThree(d[i - 1][j] + 1,         // silme
                                 d[i][j - 1] + 1,         // ekleme
                                 d[i - 1][j - 1] + cost); // değiştirme (ya da aynı kelime)

            // Yan yana iki kelimenin yer değiştirmesi (örneğin "careful attention" yerine "attention careful") tek işlem sayılır
            if (i > 1 && j > 1 &&
                a.words[i - 1] == b.words[j - 2] &&
                a.words[i - 2] == b.words[j - 1]) {
                if (d[i - 2][j - 2] + 1 < d[i][j]) d[i][j] = d[i - 2][j - 2] + 1;
            }
        }
    }

    int distance = d[m][n];
    int longer = (m > n) ? m : n;
    return 1.0 - (double)distance / longer;
}
