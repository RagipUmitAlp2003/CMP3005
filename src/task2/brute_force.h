#pragma once
#include "../task1/common.h"

inline int wordEditDistance(const vector<string>& w1, const vector<string>& w2) {
    int n = static_cast<int>(w1.size());
    int m = static_cast<int>(w2.size());

    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    for (int i = 0; i <= n; ++i) {
        dp[i][0] = i;
    }
    for (int j = 0; j <= m; ++j) {
        dp[0][j] = j;
    }

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (w1[i - 1] == w2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                int delCost = dp[i - 1][j];
                int insCost = dp[i][j - 1];
                int subCost = dp[i - 1][j - 1];
                dp[i][j] = 1 + min({delCost, insCost, subCost});
            }

            if (i > 1 && j > 1 &&
                w1[i - 1] == w2[j - 2] &&
                w1[i - 2] == w2[j - 1]) {
                dp[i][j] = min(dp[i][j], dp[i - 2][j - 2] + 1);
            }
        }
    }

    return dp[n][m];
}

inline double isSentenceMatch(const vector<string>& w1, const vector<string>& w2) {
    if (w1.empty() || w2.empty()) {
        return -1.0;
    }

    int dist = wordEditDistance(w1, w2);
    int maxLen = max(static_cast<int>(w1.size()), static_cast<int>(w2.size()));

    if (maxLen <= 3) {
        if (dist == 0) {
            return 1.0;
        } else {
            return -1.0;
        }
    }

    double similarity = 1.0 - (static_cast<double>(dist) / static_cast<double>(maxLen));
    if (dist <= 2 || similarity >= 0.75) {
        return similarity;
    } else {
        return -1.0;
    }

}

inline vector<DocResult> runBruteForce(const vector<Sentence>& mainSentences,
                                     const vector<string>& documents) {
    vector<DocResult> results;

    for (const string& docPath : documents) {
        DocResult r;
        r.name = docPath;
        r.number = numberInName(docPath);
        r.matched = 0;
        r.sentences = buildSentences(splitSentences(getFileContent(docPath)));

        for (size_t i = 0; i < mainSentences.size(); ++i) {
            for (size_t j = 0; j < r.sentences.size(); ++j) {
                double score = isSentenceMatch(mainSentences[i].words, r.sentences[j].words);
                if (score >= 0) {
                    r.matchedPositions.push_back({static_cast<int>(i), static_cast<int>(j), score});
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
