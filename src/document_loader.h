// Dosya okuma modülünün arayüzü: main_doc.txt ve documents/ içindeki dosyaları okuyan fonksiyonların bildirimleri.

#ifndef DOCUMENT_LOADER_H
#define DOCUMENT_LOADER_H

#include <string>
#include <vector>

// Bir dosyanın adı ve içindeki metnin tamamı
struct RawDocument {
    std::string name;   // örnek: "document7.txt"
    std::string text;   // dosyanın içeriği, hiç değiştirilmeden
};

// Verilen yoldaki dosyanın tamamını tek bir metin olarak okur.
// Dosya açılamazsa false döner.
bool readWholeFile(const std::string& path, std::string& out);

// Klasördeki tüm .txt dosyalarını bulur, dosya adındaki sayıya göre sıralar ve okur.
std::vector<RawDocument> loadDocuments(const std::string& folderPath);

#endif
