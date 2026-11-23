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

    printResults(results, mainSentences);

    return 0;
}
