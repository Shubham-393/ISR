#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <algorithm>
using namespace std;

//[word][document] = frequency
using InvertedIndex = map<string, map<string, int>>;


void processConflatedFile(const string& filename, InvertedIndex& index) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error opening file: " << filename << endl;
        return;
    }

    string word;
    int freq;
    while (file >> word >> freq) {
        index[word][filename] = freq; // store frequency of word in this file
    }

    file.close();
}

// Print inverted index
void printInvertedIndex(const InvertedIndex& index) {
    cout << "\n=== Inverted Index (Word -> Doc:Frequency) ===\n";
    for (const auto& [word, docMap] : index) {
        cout << word << " -> ";
        bool firstDoc = true;
        for (const auto& [doc, freq] : docMap) {
            if (!firstDoc) cout << ", ";
            cout << doc << ":" << freq;
            firstDoc = false;
        }
        cout << "\n";
    }
    cout << "=============================================\n";
}

// Save inverted index to file
void saveInvertedIndex(const InvertedIndex& index, const string& filename) {
    ofstream out(filename);
    if (!out.is_open()) {
        cerr << "Error writing to file: " << filename << endl;
        return;
    }

    out << "=== Inverted Index (Word -> Doc:Frequency) ===\n";
    for (const auto& [word, docMap] : index) {
        out << word << " -> ";
        bool firstDoc = true;
        for (const auto& [doc, freq] : docMap) {
            if (!firstDoc) out << ", ";
            out << doc << ":" << freq;
            firstDoc = false;
        }
        out << "\n";
    }
    out << "=============================================\n";
    out.close();
    cout << "\nInverted index saved to " << filename << "\n";
}

// Get documents for a word
map<string, int> getDocs(const InvertedIndex& index, const string& word) {
    if (index.count(word)) return index.at(word);
    return {};
}

// Run Boolean queries
void runQueries(const InvertedIndex& index, const vector<string>& allDocs) {
    cout << "\nEnter Boolean queries (word, AND, OR, NOT). Type 'exit' to quit.\n";
    string query;
    while (true) {
        cout << "\nQuery> ";
        getline(cin, query);
        if (query == "exit") break;

        stringstream ss(query);
        vector<string> tokens;
        string token;
        while (ss >> token) {
            transform(token.begin(), token.end(), token.begin(), ::tolower);
            tokens.push_back(token);
        }

        map<string, int> result;

        if (tokens.size() == 1) {
            result = getDocs(index, tokens[0]);
        }
        else if (tokens.size() == 3 && tokens[1] == "and") {
            auto left = getDocs(index, tokens[0]);
            auto right = getDocs(index, tokens[2]);
            for (auto& [doc, freq] : left) {
                if (right.count(doc)) {
                    result[doc] = freq + right[doc];
                }
            }
        }
        else if (tokens.size() == 3 && tokens[1] == "or") {
            result = getDocs(index, tokens[0]);
            auto right = getDocs(index, tokens[2]);
            for (auto& [doc, freq] : right) {
                result[doc] += freq;
            }
        }
        else if (tokens.size() == 2 && tokens[0] == "not") {
            auto exclude = getDocs(index, tokens[1]);
            for (auto& d : allDocs) {
                if (!exclude.count(d)) {
                    result[d] = 0; 
                }
            }
        }

        if (!result.empty()) {
            cout << "Matched documents:\n";
            for (auto& [doc, freq] : result) {
                cout << " " << doc;
                if (freq > 0) cout << " (freq=" << freq << ")";
                cout << "\n";
            }
        } else {AND
            cout << "No documents matched.\n";
        }
    }
}

int main() {
    
    vector<string> files = {
        "ml1.txt", "ml2.txt",
        "sports.txt", "sports2.txt",
        "devops1.txt", "devops2.txt"
    };

    InvertedIndex index;

   
    for (auto& f : files) processConflatedFile(f, index);

    
    printInvertedIndex(index);
    saveInvertedIndex(index, "InvertedIndex.txt");

    
    runQueries(index, files);

    return 0;
}

