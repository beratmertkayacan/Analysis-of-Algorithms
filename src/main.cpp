// Programın giriş noktası: dosyaları okur, cümlelere böler, seçilen dedektörü çalıştırır ve sonucu yazdırır.
//
// Kullanım (main_doc.txt ve documents/ klasörünün bulunduğu klasörde):
//   ./plagiarism_detector             verimli versiyon (varsayılan)
//   ./plagiarism_detector brute       brute force versiyon
//   ./plagiarism_detector benchmark   iki versiyonun farklı girdi boyutlarındaki süreleri

#include <chrono>
#include <iostream>
#include <string>
#include <vector>

#include "benchmark.h"
#include "brute_force.h"
#include "document_loader.h"
#include "efficient_detector.h"
#include "output_printer.h"
#include "text_processing.h"

int main(int argc, char* argv[]) {
    std::string mode = "efficient";
    if (argc > 1) mode = argv[1];
    if (mode != "efficient" && mode != "brute" && mode != "benchmark") {
        std::cerr << "Unknown mode: " << mode << "\n"
                  << "Usage: ./plagiarism_detector [efficient | brute | benchmark]\n";
        return 1;
    }

    // 1) Dosyaları oku
    std::string mainText;
    if (!readWholeFile("main_doc.txt", mainText)) {
        std::cerr << "Error: main_doc.txt not found. "
                     "Run the program in the folder that contains main_doc.txt and documents/.\n";
        return 1;
    }
    std::vector<RawDocument> rawDocs = loadDocuments("documents");

    // 2) Ham metinleri cümlelere ve kelimelere çevir
    std::vector<Sentence> mainSentences = processText(mainText);

    std::vector<Document> docs;
    for (const RawDocument& raw : rawDocs) {
        Document doc;
        doc.name = raw.name;
        doc.sentences = processText(raw.text);
        docs.push_back(doc);
    }

    if (mode == "benchmark") {
        runBenchmark(mainSentences, docs);
        return 0;
    }

    // 3) Seçilen dedektörü çalıştır ve sadece karşılaştırma süresini ölç
    // (dosya okuma ve cümle bölme iki versiyonda da aynı olduğu için süreye katılmaz)
    auto start = std::chrono::steady_clock::now();

    std::vector<DetectionResult> results;
    if (mode == "brute") {
        results = detectBruteForce(mainSentences, docs);
    } else {
        results = detectEfficient(mainSentences, docs);
    }

    auto end = std::chrono::steady_clock::now();
    double elapsedMs = std::chrono::duration<double, std::milli>(end - start).count();

    // 4) Sonuçları sırala ve yazdır
    printResults(results, mainSentences, docs, mode == "brute" ? "brute force" : "efficient", elapsedMs);
    return 0;
}
