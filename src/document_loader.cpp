// Dosya okuma modülünün gövdesi: klasördeki doküman dosyalarını isimlerini sabit yazmadan bulur ve metin olarak yükler.
#include "document_loader.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

namespace fs = filesystem;

bool readWholeFile(const string& path, string& out) {
    ifstream file(path);
    if (!file) {
        return false;   // dosya yok ya da açılamadı
    }
    ostringstream buffer;
    buffer << file.rdbuf();   // dosyanın tamamını bir seferde buffer'a aktar
    out = buffer.str();
    return true;
}

// "document12.txt" gibi bir addan 12 sayısını çıkarır. Adda rakam yoksa -1 döner.
static int extractNumber(const string& name) {
    int value = 0;
    bool found = false;
    for (char c : name) {
        if (c >= '0' && c <= '9') {
            value = value * 10 + (c - '0');
            found = true;
        } else if (found) {
            break;   // ilk rakam grubu bitti
        }
    }
    return found ? value : -1;
}

vector<RawDocument> loadDocuments(const string& folderPath) {
    vector<RawDocument> docs;

    if (!fs::exists(folderPath) || !fs::is_directory(folderPath)) {
        cerr << "Hata: '" << folderPath << "' klasörü bulunamadı.\n";
        return docs;
    }

    for (const auto& entry : fs::directory_iterator(folderPath)) {
        if (!entry.is_regular_file()) continue;              // alt klasörleri atla
        if (entry.path().extension() != ".txt") continue;    // .txt olmayanları atla (.DS_Store gibi)
        if (entry.path().filename() == "main_doc.txt") continue; // ana metni kaynaklarla karşılaştırma

        RawDocument doc;
        doc.name = entry.path().filename().string();
        if (!readWholeFile(entry.path().string(), doc.text)) {
            cerr << "Uyarı: " << doc.name << " okunamadı, atlandı.\n";
            continue;
        }
        docs.push_back(doc);
    }

    // directory_iterator dosyaları rastgele sırada verir, sayıya göre sırala
    sort(docs.begin(), docs.end(),
              [](const RawDocument& a, const RawDocument& b) {
                  int na = extractNumber(a.name);
                  int nb = extractNumber(b.name);
                  if (na != nb) return na < nb;
                  return a.name < b.name;   // sayı aynıysa ada göre
              });

    return docs;
}
