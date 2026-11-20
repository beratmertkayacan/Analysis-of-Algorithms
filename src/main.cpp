// Programın giriş noktası. main_doc.txt dosyasını ve documents/ klasörünü okur, brute force ya da verimli modu çalıştırır, sonucu yazdırır ve süreyi ölçer.

#include <iostream>
#include <string>
#include <vector>

#include "document_loader.h"

int main() {
    std::string mainText;
    if (!readWholeFile("main_doc.txt", mainText)) {
        std::cerr << "Hata: main_doc.txt bulunamadı. "
                     "Programı main_doc.txt ve documents/ klasörünün bulunduğu yerde çalıştırın.\n";
        return 1;
    }

    std::vector<RawDocument> docs = loadDocuments("documents");

    std::cout << "main_doc.txt: " << mainText.size() << " karakter\n";
    std::cout << "documents: " << docs.size() << " dosya bulundu\n";
    for (const RawDocument& d : docs) {
        std::cout << "  " << d.name << ": " << d.text.size() << " karakter\n";
    }
    return 0;
}
