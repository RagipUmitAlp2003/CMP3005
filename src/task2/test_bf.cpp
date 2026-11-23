#include "brute_force.h"

int main() {
    string mainText = getFileContent("main_doc.txt");
    vector<Sentence> mainSentences = buildSentences(splitSentences(mainText));
    vector<string> documents = listDocuments("documents");

    vector<DocResult> results = runBruteForce(mainSentences, documents);

    int totalMatched = 0;
    for (size_t i = 0; i < results.size(); ++i) {
        const DocResult& r = results[i];
        totalMatched += r.matched;
        double percent = mainSentences.empty() ? 0.0 : (100.0 * r.matched / mainSentences.size());
        cout << (i + 1) << ") " << r.name
             << "   similarity " << fixed << setprecision(1) << percent << "%"
             << "   (" << r.matched << " of " << mainSentences.size() << " sentences)" << endl;

        for (size_t k = 0; k < r.matchedPositions.size() && k < 5; ++k) {
            const MatchPair& p = r.matchedPositions[k];
            cout << "   \"" << mainSentences[p.mainIdx].text << "\"" << endl;
            cout << "   \"" << r.sentences[p.docIdx].text << "\"" << endl;
        }
    }

    cout << "Toplam eslesen cumle sayisi: " << totalMatched << endl;
    return 0;
}
