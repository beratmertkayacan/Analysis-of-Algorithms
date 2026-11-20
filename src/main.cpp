// Programın giriş noktası. Bu adımda dosyaları okuyup cümlelere böler ve kontrol amaçlı bilgi yazdırır.

#include <iostream>
#include <string>
#include <vector>

#include "document_loader.h"
#include "text_processing.h"

int main() {
    std::string mainText;
    if (!readWholeFile("main_doc.txt", mainText)) {
        std::cerr << "Hata: main_doc.txt bulunamadı. "
                     "Programı main_doc.txt ve documents/ klasörünün bulunduğu yerde çalıştırın.\n";
        return 1;
    }
    std::vector<RawDocument> rawDocs = loadDocuments("documents");

    // Ham metinleri cümlelere çevir
    std::vector<Sentence> mainSentences = processText(mainText);

    std::vector<Document> docs;
    for (const RawDocument& raw : rawDocs) {
        Document doc;
        doc.name = raw.name;
        doc.sentences = processText(raw.text);
        docs.push_back(doc);
    }

    // Kontrol çıktısı
    std::cout << "main_doc.txt: " << mainSentences.size() << " cümle\n";

    size_t total = 0;
    for (const Document& d : docs) {
        std::cout << "  " << d.name << ": " << d.sentences.size() << " cümle\n";
        total += d.sentences.size();
    }
    std::cout << "Dokümanlarda toplam " << total << " cümle\n\n";

    // İlk cümleyi iki haliyle göster
    if (!mainSentences.empty()) {
        std::cout << "İlk cümle (orijinal): " << mainSentences[0].original << "\n";
        std::cout << "İlk cümle (kelimeler): ";
        for (const std::string& w : mainSentences[0].words) std::cout << w << " | ";
        std::cout << "\n";
    }
    return 0;
}
