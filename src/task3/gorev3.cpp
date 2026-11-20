#include "../task1/common.h"   // shared helpers + structs (Sentence, DocResult)


// Rule (must be IDENTICAL to gorev2): n-gram match, see constants below.
const int    NGRAM_SIZE = 3;    // TODO: agree with gorev2 owner (2 or 3) these values must be same
const double THRESHOLD  = 0.60; // accross gorev 2 and 3

// Result of the best match for one main sentence inside one document
struct Match{
    int mainIdx;   // index in main sentences
    int docIdx;    // index in document sentences
    double score;  // shared n-grams / total n-grams of the main sentence
};

// TODO: own hash function for one n-gram (words[start .. start+NGRAM_SIZE-1])
// unsigned long long hashNgram(const vector<string>& words, size_t start);

// TODO: return the hashes of all n-grams of a sentence (decide short-sentence handling)
// vector<unsigned long long> ngramHashes(const vector<string>& words);

// TODO: build index over the MAIN document: n-gram hash -> list of main sentence ids
// (use a hash map from the standard library)
// void buildIndex(const vector<Sentence>& mainSentences /*, index */);

// TODO: scan ONE document: for each doc sentence, look up its n-gram hashes in the index,
// count shared n-grams per candidate main sentence, apply THRESHOLD,
// keep the best doc sentence per main sentence. Return the matches.
// vector<Match> matchDocument(const vector<Sentence>& docSentences /*, index, mainSentences */);

int main(){
    // 1. Read + split + normalize main document
    string mainText = getFileContent("main_doc.txt");
    vector<Sentence> mainSentences = buildSentences(splitSentences(mainText));

    // 2. TODO: build the n-gram index over mainSentences

    // 3. List documents
    vector<string> documents = listDocuments("documents");
    vector<DocResult> results;

    // 4. For each document: read, split, match via index, fill DocResult
    for(const string& docPath : documents){
        DocResult r;
        r.name = docPath;
        r.number = numberInName(docPath);
        r.matched = 0;
        r.sentences = buildSentences(splitSentences(getFileContent(docPath)));
        // TODO: matches = matchDocument(...); fill r.matched and r.matchedPositions
        //       (pairs of main idx, doc idx; sort by score so top 5 are the most similar)
        results.push_back(r);
    }

    // 5. Sort: most matched first, tie -> document number
    sort(results.begin(), results.end(), [](const DocResult& a, const DocResult& b){
        if (a.matched != b.matched) return a.matched > b.matched;
        return a.number < b.number;
    });

    // 6. Output (same format as gorev1 / gorev2)
    for (size_t i = 0; i < results.size(); ++i) {
        const DocResult& r = results[i];
        double percent = mainSentences.empty() ? 0.0 : 100.0 * r.matched / mainSentences.size();
        cout << (i + 1) << ") " << r.name << "   similarity " << fixed << setprecision(1) << percent << "%" << endl;
        for (size_t k = 0; k < r.matchedPositions.size() && k < 5; ++k) {
            pair<int,int> p = r.matchedPositions[k];
            cout << "   \"" << mainSentences[p.first].text << "\"" << endl;
            cout << "   \"" << r.sentences[p.second].text << "\"" << endl;
        }
    }
    return 0;
}
