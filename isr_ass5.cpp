#include <iostream>
#include <vector>
#include <unordered_set>
#include <iomanip>
#include <cmath>
using namespace std;

int main() {
    // Relevant documents (R)
    unordered_set<int> R = {3, 5, 9, 25, 39, 44, 56, 71, 89, 123};

    // Retrieved documents sequence (A)
    vector<int> A = {123, 84, 56, 6, 38, 9, 511, 129, 187, 25, 48, 250, 113, 3};

    int Ra = 0;  // count of relevant retrieved
    vector<int> retrieved;

    // Print Header
    cout << left << setw(55) << "Documents"
         << "| " << setw(3) << "Ra"
         << "| " << setw(3) << "A"
         << "| " << setw(12) << "Precision(%)"
         << "| " << setw(10) << "Recall(%)"
         << "|\n";
    cout << string(90, '-') << endl;

    // Store precision and recall values for F(j), E(j)
    vector<double> precisions, recalls;

    // Document processing
    for (size_t i = 0; i < A.size(); ++i) {
        retrieved.push_back(A[i]);
        if (R.find(A[i]) != R.end()) Ra++;

        double precision = (double)Ra / retrieved.size();
        double recall    = (double)Ra / R.size();

        precisions.push_back(precision);
        recalls.push_back(recall);

        // Format document list with d prefix
        string docs = "";
        for (size_t j = 0; j <= i; ++j) {
            docs +=  to_string(retrieved[j]);
            if (j != i) docs += ",";
        }

        // Output table row
        cout << left << setw(55) << docs
             << "| " << setw(3) << Ra
             << "| " << setw(3) << retrieved.size()
             << "| " << setw(12) << fixed << setprecision(2) << precision * 100
             << "| " << setw(10) << recall * 100
             << "|\n";
    }

    cout << "\nHarmonic mean and E-value\n";
    cout << "Enter value of j (0 - " << A.size() - 1 << ") to find F(j) and E(j): ";
    int j;
    cin >> j;

    if (j < 0 || j >= (int)A.size()) {
        cout << "Invalid index.\n";
        return 1;
    }

    double P = precisions[j];
    double Rj = recalls[j];
    double F1 = (P + Rj > 0) ? 2 * P * Rj / (P + Rj) : 0;
    double E1 = 1.0 - F1;

    cout << "\nHarmonic mean (F1) is: [" << fixed << setprecision(2) << F1 << "]\n\n";

    // Print E-values for different β
    double b_values[] = {2.0, 1.0, 0.5};
    cout << "+----------------------+\n";
    cout << "|       E-Value        |\n";
    cout << "+----------------------+\n";
    cout << "| b > 1 | b = 1 | b < 1 |\n";
    cout << "+----------------------+\n";
    cout << "|";

    for (double b : b_values) {
        double beta2 = b * b;
        double E = (P + Rj > 0)
                   ? 1.0 - ((1 + beta2) * P * Rj) / (beta2 * P + Rj)
                   : 1.0;
        cout << " " << fixed << setprecision(2) << E << "   |";
    }
    cout << "\n+----------------------+\n";

    return 0;
}

