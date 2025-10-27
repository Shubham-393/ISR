#include <bits/stdc++.h>
using namespace std;

// A simple function to perform suffix stripping (stemming)
string stemWord(string word) {
    // Rule for 'ness'
    if (word.length() > 4 && word.substr(word.length() - 4) == "ness") {
        return word.substr(0, word.length() - 4);
    }
    // 'ful'
    if (word.length() > 3 && word.substr(word.length() - 3) == "ful") {
        return word.substr(0, word.length() - 3);
    }
    // 'ing'
    if (word.length() > 3 && word.substr(word.length() - 3) == "ing") {
        return word.substr(0, word.length() - 3);
    }
    // 'ly'
    if (word.length() > 2 && word.substr(word.length() - 2) == "ly") {
        return word.substr(0, word.length() - 2);
    }
    //  'ed'
    if (word.length() > 2 && word.substr(word.length() - 2) == "ed") {
        return word.substr(0, word.length() - 2);
    }
    // 's' (plurals)
    if (word.length() > 1 && word.back() == 's') {
        word.pop_back();
    }
    return word;
}

int main() {
    
    const unordered_set<string> stopwords = {
        "a", "about", "above", "across", "after", "afterwards", "again", "against",
        "all", "almost", "alone", "along", "already", "also", "although", "always",
        "am", "among", "amongst", "an", "and", "another", "any", "anyhow", "anyone",
        "anything", "anyway", "anywhere", "are", "around", "as", "at", "be",
        "became", "because", "become", "becomes", "becoming", "been", "before",
        "beforehand", "behind", "being", "below", "beside", "besides", "between",
        "beyond", "both", "but", "by", "can", "cannot", "co", "could", "did", "do",
        "does", "doing", "down", "during", "each", "eg", "either", "else", "elsewhere",
        "enough", "etc", "even", "ever", "every", "everyone", "everything",
        "everywhere", "except", "few", "for", "from", "further", "had", "has", "have",
        "he", "hence", "her", "here", "hereafter", "hereby", "herein", "hereupon",
        "hers", "herself", "him", "himself", "his", "how", "however", "i", "ie", "if",
        "in", "into", "is", "it", "its", "itself", "just", "last", "latter", "latterly",
        "least", "less", "ltd", "many", "may", "me", "meanwhile", "might", "more",
        "moreover", "most", "mostly", "much", "must", "my", "myself", "namely",
        "neither", "never", "nevertheless", "next", "no", "nobody", "none", "noone",
        "nor", "not", "nothing", "now", "nowhere", "of", "off", "often", "on", "once",
        "one", "only", "onto", "or", "other", "others", "otherwise", "our", "ours",
        "ourselves", "out", "over", "own", "per", "perhaps", "put", "rather", "re",
        "same", "see", "seem", "seemed", "seeming", "seems", "several", "she",
        "should", "since", "so", "some", "somehow", "someone", "something",
        "sometime", "sometimes", "somewhere", "still", "such", "than", "that", "the",
        "their", "them", "themselves", "then", "thence", "there", "thereafter",
        "thereby", "therefore", "therein", "thereupon", "these", "they", "this",
        "those", "though", "through", "throughout", "thru", "thus", "to", "together",
        "too", "top", "toward", "towards", "under", "until", "up", "upon", "us",
        "very", "via", "was", "we", "well", "were", "what", "whatever", "when",
        "whence", "whenever", "where", "whereafter", "whereas", "whereby", "wherein",
        "whereupon", "wherever", "whether", "which", "while", "who", "whoever",
        "whole", "whom", "whose", "why", "will", "with", "within", "without", "would",
        "yet", "you", "your", "yours", "yourself", "yourselves"
    };


    // Open the input and output files
    ifstream inputFile("input.txt");
    ofstream outputFile("output.txt");

    if (!inputFile.is_open()) {
        cout << "Error: Could not open input.txt" << endl;
        return 1;
    }
    if (!outputFile.is_open()) {
        cout << "Error: Could not create output.txt" << endl;
        return 1;
    }

    map<string, int> keywordFrequencies;
    string word;

    // Read the file one word at a time
    while (inputFile >> word) {
        // Clean the word (lowercase and no punctuation)
        transform(word.begin(), word.end(), word.begin(), ::tolower);
        word.erase(remove_if(word.begin(), word.end(), ::ispunct), word.end());
        
        // If the word is useful (not a stopword and not empty)
        if (!word.empty() && stopwords.find(word) == stopwords.end()) {
            // Get the root word and count it
            string keyword = stemWord(word);
            if (!keyword.empty()) {
                keywordFrequencies[keyword]++;
            }
        }
    }

    // Write the results to the output file
    outputFile << "--- Document Keywords ---\n";
    outputFile << "Keyword\t\tFrequency\n";
    outputFile << "-------------------------\n";
    int count = 1;
    for (const auto& pair : keywordFrequencies) {
        outputFile << count++ << ". " << pair.first << "\t\t" << pair.second << "\n";
    }

    // Close the files and confirm completion
    inputFile.close();
    outputFile.close();
    cout << "Process complete. Results saved to output.txt" << endl;

    return 0;
}