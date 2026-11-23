// common.h - shared helpers from gorev1 for gorev2 (brute force) and gorev3 (efficient).
// Functions are inline so several .cpp files can include this.
#pragma once
#include <iostream> //cout, cerr
#include <fstream> //ifstream
#include <sstream> //stringstream
#include <string> //string
#include <map> //map
#include <vector> //vector
#include <algorithm> //sort, find
#include <filesystem> //filesystem
#include <cctype> //isalnum, tolower
#include <iomanip> // For std::quoted

using namespace std;
// Define the Sentence and DocResult structures
struct Sentence{
    string text;
    vector<string> words;
};

struct MatchPair {
    int mainIdx;  // index into mainSentences
    int docIdx;   // index into DocResult
    double score; // 1.0 = identical, lower = more
};

struct DocResult{
    string name;
    long long number;
    int matched;
    vector<MatchPair> matchedPositions;
    vector<Sentence> sentences;
};

inline void sortMatchesByScore(DocResult& r) {
    sort(r.matchedPositions.begin(), r.matchedPositions.end(),
        [](const MatchPair& a, const MatchPair& b) {
            if (a.score != b.score) return a.score > b.score;
            return a.mainIdx < b.mainIdx;
        });
}
// Function to normalize words in a sentence
inline vector<string> normalizeWords(const string& sentence)
{
    vector<string> words;
    string currentWord;
    for (unsigned char c : sentence) {// Use unsigned char to avoid issues with negative values
        if (isalnum((unsigned char)c) || c == '\'') { // Include apostrophes in words
            currentWord += (char)tolower((unsigned char)c); // Convert to lowercase
        } else { // Non-alphanumeric character, end of a word
            if (!currentWord.empty()) {// If we have a current word, add it to the list
                words.push_back(currentWord);// Add the current word to the list
                currentWord.clear();// Clear the current word for the next one
            }
        }
    }
    if (!currentWord.empty()) {// If there's a word left at the end, add it to the list
        words.push_back(currentWord);// Add the last word to the list
    }
    return words;// Return the list of normalized words
}
// Function to build Sentence objects from strings
inline vector<Sentence> buildSentences(const vector<string>& sentenceStrings) {
    vector<Sentence> sentences;
    for (const string& text : sentenceStrings) {
        Sentence s; // Create a new Sentence object
        s.text = text; // Assign the text to the Sentence object
        s.words = normalizeWords(text); // Normalize the words and assign to the Sentence object
        sentences.push_back(s); // Add the Sentence object to the sentences vector
    }
    return sentences; // Return the vector of Sentence objects
}

// Function to check if two vectors of words are the same
inline bool sameWords(const vector<string>& words1, const vector<string>& words2) {
    if (words1.size() != words2.size()) return false;// If the sizes are different, they can't be the same
    for (size_t i = 0; i < words1.size(); ++i) {// Iterate through the words and compare them
        if (words1[i] != words2[i]) return false;
    }
    return true;
}
// Function to check if a word is an abbreviation
inline bool isAbbreviation(const string& word) {
    if (word.length() == 2 && word[0] >= 'A' && word[0] <= 'Z' && word[1] == '.') {// Check for single-letter abbreviations like "A."
    return true;
}
    vector<string> abbreviations = {"Mr.", "Mrs.", "Dr.", "Prof.", "Sr.", "Jr.", "St.", "Gen.", "Hon.", "Capt.", "Col.", "Gov.", "Lieut.", "Rev.", "Messrs.", "No."};// List of common abbreviations
    return find(abbreviations.begin(), abbreviations.end(), word) != abbreviations.end(); // Check if the word is in the list of abbreviations
}
// Function to trim whitespace from the beginning and end of a string
inline string trim(const string& str){
    size_t first = str.find_first_not_of(" \t\n\r"); // Find the first non-whitespace character
    if (first == string::npos) {// If the string is all whitespace, return an empty string
        return "";
    }
    size_t last = str.find_last_not_of(" \t\n\r");// Find the last non-whitespace character
    return str.substr(first, (last - first + 1));// Return the trimmed string
}
// Function to split text into sentences
inline vector<string> splitSentences(const string& text) {
    vector<string> sentences;
    string current;
    for (size_t i = 0; i < text.length(); ++i) {// Iterate through each character in the text
        current += text[i];
        if (text[i] == '.' || text[i] == '!' || text[i] == '?') {// Check for sentence-ending punctuation
            if (i + 1 == text.length() || text[i + 1] == ' ' || text[i + 1] == '\n' || text[i + 1] == '\r') {
                                if (text[i] == '.') {// Check if the period is part of an abbreviation
                    size_t start = i;// Start from the current position and move backwards to find the start of the word
                    while (start > 0 && ((text[start - 1] >= 'a' && text[start - 1] <= 'z') || (text[start - 1] >= 'A' && text[start - 1] <= 'Z'))) {
                        start--;
                    }// Extract the word before the period
                    string word = text.substr(start, i - start + 1);
                    if (isAbbreviation(word)) continue;
                } // If it's not an abbreviation, we can consider it the end of a sentence
                sentences.push_back(trim(current));
                current.clear();
            }
        }
    }// Add any remaining text as a sentence if it's not empty
    if (!trim(current).empty()) {
        sentences.push_back(trim(current));
    }
    return sentences;
}
// Function to get the content of a file
namespace fs = filesystem;// Alias for filesystem namespace
inline string getFileContent(const string& filePath) {
    ifstream file(filePath);
    if (!file.is_open()) {
        cerr << "Error opening file: " << filePath << endl;
        return "";
    }
    stringstream buffer;// Create a stringstream to hold the file content
    buffer << file.rdbuf();// Read the file content into the stringstream
    return buffer.str();// Return the content as a string
}

// Extracts the document number from the file name only (not the folder path).
// Uses the last run of digits: "documents/document18.txt" -> 18.
inline long long numberInName(const string& path) {
    string name = fs::path(path).stem().string();   // "document18"
    long long number = 0;
    bool inDigits = false;
    for (char c : name) {
        if (c >= '0' && c <= '9') {
            if (!inDigits) number = 0;   // a new digit run starts: forget the old one
            number = number * 10 + (c - '0');
            inDigits = true;
        } else {
            inDigits = false;
        }
    }
    return number;
}
// Function to list all .txt documents in a directory and sort them by the number in their names
inline vector<string> listDocuments(const string& directoryPath){
    vector<string> names;

    for (const auto& entry : fs::directory_iterator(directoryPath)) {// Iterate through each entry in the directory
        if (entry.is_regular_file() && entry.path().extension() == ".txt") {// Check if the entry is a regular file with a .txt extension
            names.push_back(entry.path().string());
        }
    }// Sort by the number in the file name; same number -> alphabetical
    sort(names.begin(), names.end(), [](const string& a, const string& b) {
        long long na = numberInName(a), nb = numberInName(b);
        if (na != nb) return na < nb;
        return a < b;   // if same number, fall back to alphabetical order
    });
    return names;
}

// Prints results in the format required by the spec:
// "1) document7.txt   similarity 42.5%" followed by up to 5 sentence pairs.
inline void printResults(const vector<DocResult>& results,
                        const vector<Sentence>& mainSentences) {
    for (size_t i = 0; i < results.size(); ++i) {
        const DocResult& r = results[i];
        double percent = mainSentences.empty()
            ? 0.0
            : (100.0 * r.matched / mainSentences.size());

        cout << (i + 1) << ") " << fs::path(r.name).filename().string()
            << "   similarity " << fixed << setprecision(1) << percent << "%" << endl;

        for (size_t k = 0; k < r.matchedPositions.size() && k < 5; ++k) {
            const MatchPair& p = r.matchedPositions[k];
            cout << "   \"" << mainSentences[p.mainIdx].text << "\"" << endl;
            cout << "   \"" << r.sentences[p.docIdx].text << "\"" << endl;
        }
    }
}