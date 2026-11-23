#include "task3/efficient.h"
#include <cstring>

int main(int argc, char* argv[]) {
    bool useBruteForce = false;
    if (argc > 1 && strcmp(argv[1], "--bruteforce") == 0) {
        useBruteForce = true;
    }

    string mainText = getFileContent("main_doc.txt");
    vector<Sentence> mainSentences = buildSentences(splitSentences(mainText));
    vector<string> documents = listDocuments("documents");

    vector<DocResult> results = useBruteForce
        ? runBruteForce(mainSentences, documents)
        : runEfficient(mainSentences, documents);

    for (size_t i = 0; i < results.size(); ++i) {
        const DocResult& r = results[i];
        double percent = mainSentences.empty()
            ? 0.0
            : (100.0 * r.matched / mainSentences.size());

        cout << (i + 1) << ") " << r.name
             << "   similarity " << fixed << setprecision(1) << percent << "%"
             << "   (" << r.matched << " of " << mainSentences.size() << " sentences)" << endl;

        for (size_t k = 0; k < r.matchedPositions.size() && k < 5; ++k) {
            const MatchPair& p = r.matchedPositions[k];
            cout << "   \"" << mainSentences[p.mainIdx].text << "\"" << endl;
            cout << "   \"" << r.sentences[p.docIdx].text << "\"" << endl;
        }
    }

    return 0;
}
