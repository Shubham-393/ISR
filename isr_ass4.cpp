#include <iostream>
#include <vector>
#include <unordered_set>
#include <iomanip>
using namespace std;

int main() {
    // Relevant documents (R)
    unordered_set<int> R = {3, 5, 9, 25, 39, 44, 56, 71, 89, 123};

    // Retrieved documents sequence (A)
    vector<int> A = {123, 84, 56, 6, 38, 9, 511, 129, 187, 25, 48, 250, 113, 3};

    int Ra = 0;  // count of relevant retrieved
    vector<int> retrieved; // documents retrieved so far

    // Print table header
    cout << left << setw(45) << "Documents Retrieved"
         << "| " << setw(4) << "Ra"
         << "| " << setw(4) << "A"
         << "| " << setw(12) << "Precision(%)"
         << "| " << setw(10) << "Recall(%)"
         << "|\n";

    cout << string(90, '-') << endl;

    // Step by step evaluation
    for (size_t i = 0; i < A.size(); i++) {
        retrieved.push_back(A[i]);

        if (R.find(A[i]) != R.end()) {
            Ra++; // relevant retrieved
        }

        double precision = (double)Ra / retrieved.size() * 100.0;
        double recall    = (double)Ra / R.size() * 100.0;

        // Format document list as dX
        string docs = "";
        for (size_t j = 0; j <= i; j++) {
            docs +=  to_string(retrieved[j]);
            if (j != i) docs += ",";
        }

        // Print row with proper alignment
        cout << left << setw(45) << docs
             << "| " << setw(4) << Ra
             << "| " << setw(4) << retrieved.size()
             << "| " << setw(12) << fixed << setprecision(2) << precision
             << "| " << setw(10) << fixed << setprecision(2) << recall
             << "|\n";
    }

    return 0;
}
