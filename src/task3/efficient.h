#pragma once
#include "../task2/brute_force.h"
#include <unordered_map>
#include <unordered_set>
#include <cstdint>

inline uint64_t computeSentenceHash(const vector<string>& words) {
    const uint64_t base = 1315423911ULL;
    const uint64_t mod = 1000000007ULL;
    uint64_t hash = 1469598103934665603ULL;

    for (const string& w : words) {
        hash = (hash * base + 37ULL) % mod;
        for (unsigned char c : w) {
            hash = (hash * base + static_cast<uint64_t>(c) + 1ULL) % mod;
        }
    }
    return hash;
}

inline string makeBigramKey(const string& a, const string& b) {
    return a + "\x1f" + b;
}

// 2 edits can break at most 6 bigrams (a swap breaks 3),
// which is every bigram of a sentence with 7 words or fewer.
const int SHORT_SENTENCE_MAX = 7;
inline vector<DocResult> runEfficient(const vector<Sentence>& mainSentences,
                                    const vector<string>& documents) {
    vector<DocResult> results;

    vector<uint64_t> mainHashes(mainSentences.size());
    for (size_t i = 0; i < mainSentences.size(); ++i) {
        mainHashes[i] = computeSentenceHash(mainSentences[i].words);
    }

    for (const string& docPath : documents) {
        DocResult r;
        r.name = docPath;
        r.number = numberInName(docPath);
        r.matched = 0;
        r.sentences = buildSentences(splitSentences(getFileContent(docPath)));

        unordered_map<uint64_t, vector<int>> exactHashTable;
        unordered_map<string, vector<int>> bigramIndex;
        unordered_map<int, vector<int>> byLength;

        for (size_t j = 0; j < r.sentences.size(); ++j) {
            uint64_t h = computeSentenceHash(r.sentences[j].words);
            exactHashTable[h].push_back(static_cast<int>(j));
            byLength[static_cast<int>(r.sentences[j].words.size())].push_back(static_cast<int>(j));

            const auto& w = r.sentences[j].words;
            if (w.size() >= 2) {
                unordered_set<string> seenBigrams;
                for (size_t k = 0; k + 1 < w.size(); ++k) {
                    string bg = makeBigramKey(w[k], w[k + 1]);
                    if (seenBigrams.insert(bg).second) {
                        bigramIndex[bg].push_back(static_cast<int>(j));
                    }
                }
            }
        }

        for (size_t i = 0; i < mainSentences.size(); ++i) {
            bool found = false;

            auto hIt = exactHashTable.find(mainHashes[i]);
            if (hIt != exactHashTable.end()) {
                for (int candIdx : hIt->second) {
                    if (sameWords(mainSentences[i].words, r.sentences[candIdx].words)) {
                        r.matchedPositions.push_back({static_cast<int>(i), candIdx, 1.0});
                        r.matched++;
                        found = true;
                        break;
                    }
                }
            }

            if (found) {
                continue;
            }

            unordered_set<int> candidates;
            const auto& mw = mainSentences[i].words;
            int L = static_cast<int>(mw.size());
            if (L >= 2) {
                unordered_map<int, int> hits;   // doc sentence index -> shared bigram count
                for (size_t k = 0; k + 1 < mw.size(); ++k) {
                    string bg = makeBigramKey(mw[k], mw[k + 1]);
                    auto bIt = bigramIndex.find(bg);
                    if (bIt != bigramIndex.end()) {
                        for (int candIdx : bIt->second) {
                            hits[candIdx]++;
                        }
                    }
                }

                int need = (L - 1) - max(6, (3 * L) / 4);
                for (auto& [candIdx, count] : hits) {
                    if (count >= need) {
                        candidates.insert(candIdx);
                    }
                }
            }

            // Short sentences can lose every bigram to small edits,
            // so also check all doc sentences of similar length.
            if (L <= SHORT_SENTENCE_MAX) {
                for (int len = L - 2; len <= L + 2; ++len) {
                    auto lIt = byLength.find(len);
                    if (lIt != byLength.end()) {
                        for (int candIdx : lIt->second) {
                            candidates.insert(candIdx);
                        }
                    }
                }
            }

            for (int candIdx : candidates) {
                double score = isSentenceMatch(mainSentences[i].words, r.sentences[candIdx].words);
                if (score >= 0) {
                    r.matchedPositions.push_back({static_cast<int>(i), candIdx, score});
                    r.matched++;
                    break;
                }
            }
        }

        sortMatchesByScore(r);
        results.push_back(r);
    }

    sort(results.begin(), results.end(), [](const DocResult& a, const DocResult& b) {
        if (a.matched != b.matched) return a.matched > b.matched;
        if (a.number != b.number) return a.number < b.number;
        return a.name < b.name;
    });

    return results;
}
