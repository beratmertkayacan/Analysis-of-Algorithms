// İki dedektörün de (brute force ve verimli) döndürdüğü ortak sonuç yapıları.
// Ayrı bir dosyada durması sayesinde output_printer hangi dedektörün çalıştığını bilmek zorunda kalmaz.

#ifndef DETECTION_RESULT_H
#define DETECTION_RESULT_H

#include <string>
#include <vector>

using namespace std;

// Eşleşen bir cümle çifti. Cümlelerin kendisini değil, listedeki sıralarını tutar.
struct SentenceMatch {
    int mainIndex;      // main_doc.txt içindeki cümlenin sırası
    int documentIndex;  // dokümandaki eşleşen cümlenin sırası
    double score;       // 0 ile 1 arası benzerlik skoru
};

// Bir dokümanın sonucu
struct DetectionResult {
    string documentName;
    double similarity = 0.0;            // yüzde: eşleşen main cümlesi / tüm main cümleleri
    vector<SentenceMatch> matches; // her main cümlesi için en fazla bir eşleşme
};

#endif
