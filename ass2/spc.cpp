#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <set>
#include <cmath>
using namespace std;

double cosine(const vector<double>& a, const vector<double>& b) {
    double dot = 0, a2 = 0, b2 = 0;
    for (size_t i = 0; i < a.size(); i++) {
        dot += a[i] * b[i];
        a2 += a[i] * a[i];
        b2 += b[i] * b[i];
    }
    return (a2 && b2) ? dot / (sqrt(a2) * sqrt(b2)) : 0;
}

vector<double> centroid(const vector<vector<double>>& docs, const vector<int>& ids) {
    vector<double> c(docs[0].size(), 0);
    for (int id : ids)
        for (size_t i = 0; i < c.size(); i++)
            c[i] += docs[id][i];
    for (double& v : c)
        v /= ids.size();
    return c;
}

int main() {
    vector<string> fn = {
        "devops1.txt", "devops2.txt", "ml1.txt", "ml2.txt",
        "sports.txt", "sports2.txt"
    };
    int n = fn.size();
    vector<map<string, int>> freq(n);
    set<string> vocab;

    for (int i = 0; i < n; i++) {
        ifstream f(fn[i]);
        string term;
        int val;
        while (f >> term >> val) {
            freq[i][term] = val;
            vocab.insert(term);
        }
    }

    vector<string> terms(vocab.begin(), vocab.end());
    vector<vector<double>> vecs(n, vector<double>(terms.size(), 0));
    for (int i = 0; i < n; i++)
        for (size_t j = 0; j < terms.size(); j++)
            vecs[i][j] = freq[i][terms[j]];

    double h;
    cout << "Enter similarity threshold: ";
    cin >> h;

    vector<vector<int>> clusters = {{0}};
    vector<vector<double>> reps = {vecs[0]};

    for (int i = 1; i < n; i++) {
        int best = -1;
        double maxSim = 0;
        for (size_t j = 0; j < reps.size(); j++) {
            double sim = cosine(vecs[i], reps[j]);
            if (sim > maxSim) maxSim = sim, best = j;
        }
        if (maxSim > h) {
            clusters[best].push_back(i);
            reps[best] = centroid(vecs, clusters[best]);
        } else {
            clusters.push_back({i});
            reps.push_back(vecs[i]);
        }
    }

    cout << "\nClusters:\n";
    for (size_t i = 0; i < clusters.size(); i++) {
        cout << "C" << i + 1 << " = { ";
        for (int docID : clusters[i])
            cout << fn[docID] << " ";
        cout << "}\n";
    }

    return 0;
}

