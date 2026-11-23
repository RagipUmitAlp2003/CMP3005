#include "efficient.h"
#include <chrono>

namespace {

string prepareSyntheticDataset(int targetDocCount, const vector<string>& baseDocs) {
    fs::path tempDir = fs::temp_directory_path() / ("cmp3005_bench_" + to_string(targetDocCount));
    fs::remove_all(tempDir);
    fs::create_directories(tempDir);

    for (int i = 0; i < targetDocCount; ++i) {
        const string& srcPath = baseDocs[i % static_cast<int>(baseDocs.size())];
        string content = getFileContent(srcPath);
        fs::path outFile = tempDir / ("document" + to_string(i + 1) + ".txt");
        ofstream ofs(outFile);
        ofs << content;
    }

    return tempDir.string();
}

// Sorted indices of the main_doc.txt sentences that matched in one document.
vector<int> matchedMainSentences(const DocResult& r) {
    vector<int> ids;
    for (const MatchPair& p : r.matchedPositions) ids.push_back(p.mainIdx);
    sort(ids.begin(), ids.end());
    return ids;
}

// True if both versions rank the documents the same way
bool resultsMatch(const vector<DocResult>& a, const vector<DocResult>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (a[i].name != b[i].name || a[i].matched != b[i].matched) {
            return false;
        }
        if (matchedMainSentences(a[i]) != matchedMainSentences(b[i])) {
            return false;
        }
    }
    return true;
}

} // namespace

int main() {
    string mainText = getFileContent("main_doc.txt");
    vector<Sentence> mainSentences = buildSentences(splitSentences(mainText));
    vector<string> baseDocs = listDocuments("documents");

    if (baseDocs.empty()) {
        cerr << "documents/ klasorunde dosya bulunamadi." << endl;
        return 1;
    }

    vector<int> sizes = {20, 50, 100, 150, 200};
    cout << "Docs | BruteForce (ms) | Efficient (ms) | SameResults" << endl;
    cout << "-----+-----------------+----------------+------------" << endl;

    for (int sz : sizes) {
        string datasetDir = prepareSyntheticDataset(sz, baseDocs);
        vector<string> docs = listDocuments(datasetDir);

        auto t1Start = chrono::high_resolution_clock::now();
        vector<DocResult> bfRes = runBruteForce(mainSentences, docs);
        auto t1End = chrono::high_resolution_clock::now();

        auto t2Start = chrono::high_resolution_clock::now();
        vector<DocResult> efRes = runEfficient(mainSentences, docs);
        auto t2End = chrono::high_resolution_clock::now();

        double bfMs = chrono::duration<double, milli>(t1End - t1Start).count();
        double efMs = chrono::duration<double, milli>(t2End - t2Start).count();
        bool ok = resultsMatch(bfRes, efRes);

        cout << setw(4) << sz << " | "
             << setw(15) << fixed << setprecision(2) << bfMs << " | "
             << setw(14) << fixed << setprecision(2) << efMs << " | "
             << (ok ? "YES" : "NO") << endl;

        fs::remove_all(datasetDir);
    }

    return 0;
}
