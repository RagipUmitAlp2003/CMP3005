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

struct DocResult{
    string name;
    int number;
    int matched;
    vector<pair<int,int>> matchedPositions;
    vector<Sentence> sentences;
};
// Function to normalize words in a sentence
vector<string> normalizeWords(const string& sentence)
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
vector<Sentence> buildSentences(const vector<string>& sentenceStrings) {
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
bool sameWords(const vector<string>& words1, const vector<string>& words2) {
    if (words1.size() != words2.size()) return false;// If the sizes are different, they can't be the same
    for (size_t i = 0; i < words1.size(); ++i) {// Iterate through the words and compare them
        if (words1[i] != words2[i]) return false;
    }
    return true;
}
// Function to check if a word is an abbreviation
bool isAbbreviation(const string& word) {
    if (word.length() == 2 && word[0] >= 'A' && word[0] <= 'Z' && word[1] == '.') {// Check for single-letter abbreviations like "A."
    return true;
}
    vector<string> abbreviations = {"Mr.", "Mrs.", "Dr.", "Prof.", "Sr.", "Jr.", "St.", "Gen.", "Hon.", "Capt.", "Col.", "Gov.", "Lieut.", "Rev.", "Messrs.", "No."};// List of common abbreviations
    return find(abbreviations.begin(), abbreviations.end(), word) != abbreviations.end(); // Check if the word is in the list of abbreviations
}
// Function to trim whitespace from the beginning and end of a string
string trim(const string& str){
    size_t first = str.find_first_not_of(" \t\n\r"); // Find the first non-whitespace character
    if (first == string::npos) {// If the string is all whitespace, return an empty string
        return "";
    }
    size_t last = str.find_last_not_of(" \t\n\r");// Find the last non-whitespace character
    return str.substr(first, (last - first + 1));// Return the trimmed string
}
// Function to split text into sentences
vector<string> splitSentences(const string& text) {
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
string getFileContent(const string& filePath) {
    ifstream file(filePath);
    if (!file.is_open()) {
        cerr << "Error opening file: " << filePath << endl;
        return "";
    }
    stringstream buffer;// Create a stringstream to hold the file content
    buffer << file.rdbuf();// Read the file content into the stringstream
    return buffer.str();// Return the content as a string
}

int numberInName(const string& fileName){// Function to extract a number from a file name
    int number = 0;
    for(char c: fileName){// Iterate through each character in the file name
        if(c >= '0' && c <= '9'){// Check if the character is a digit
            number = number * 10 + (c - '0');// Update the number by shifting the previous digits and adding the new digit
        }
    }
    return number;// Return the extracted number
}
// Function to list all .txt documents in a directory and sort them by the number in their names
vector<string> listDocuments(const string& directoryPath){
    vector<string> names;
    for (const auto& entry : fs::directory_iterator(directoryPath)) {// Iterate through each entry in the directory
        if (entry.is_regular_file() && entry.path().extension() == ".txt") {// Check if the entry is a regular file with a .txt extension
            names.push_back(entry.path().string());
        }
    }// Sort the document names based on the number extracted from their names
    sort(names.begin(),names.end(), [](const string& a, const string& b){// Lambda function to compare two file names based on the number in their names
        return numberInName(a) < numberInName(b);
    });
    return names;
}

int main(){
    string mainText = getFileContent("main_doc.txt");
    vector<string> sentenceStrings = splitSentences(mainText);
    vector<string> documents = listDocuments("documents");
    vector<DocResult> results;
    // Process each document and compare its sentences with the main document's sentences
    for(const string& docPath : documents){
        DocResult r; 
        r.name = docPath; // Store the document path in the result
        r.number = numberInName(docPath); // Extract and store the number from the document name
        r.matched = 0; // Initialize the matched count to zero
        vector<Sentence> docSentences = buildSentences(splitSentences(getFileContent(docPath)));
        r.sentences = docSentences;
        for(size_t m = 0; m < sentenceStrings.size(); ++m){// Iterate through each sentence in the main document
            Sentence mainSentence;
            mainSentence.text = sentenceStrings[m];
            mainSentence.words = normalizeWords(sentenceStrings[m]);
            for(size_t n = 0; n < docSentences.size(); ++n){ // Iterate through each sentence in the current document
                if(sameWords(mainSentence.words, docSentences[n].words)){
                    r.matchedPositions.push_back({(int)m, (int)n});
                    r.matched++;
                    break; // Assuming we only want the first match for each main sentence
                }
            }
        }
        results.push_back(r);
    }// Sort the results based on the number of matched sentences and then by document number
    sort(results.begin(), results.end(), [](const DocResult& a, const DocResult& b){
        if (a.matched != b.matched) return a.matched > b.matched;
            return a.number < b.number;
    });// Output the results
     for (size_t i = 0; i < results.size(); ++i) {
        const DocResult& r = results[i];// Get the current result
        double percent = 100.0 * r.matched / sentenceStrings.size();// Calculate the percentage of matched sentences
        // Output the document name, similarity percentage, and matched sentence count
        cout << (i + 1) << ") " << r.name << "   similarity " << fixed << setprecision(1) << percent << "%   (" << r.matched << " of " << sentenceStrings.size() << " sentences)" << endl;
        // Output the matched sentences, limiting to the first 5 matches
        for (size_t k = 0; k < r.matchedPositions.size() && k < 5; ++k) {
            pair<int, int> p = r.matchedPositions[k];
            cout << "   \"" << sentenceStrings[p.first] << "\"" << endl;
            cout << "   \"" << r.sentences[p.second].text << "\"" << endl;
        }
    }
}