#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void genPermutations(vector<int> a) {
    sort(a.begin(), a.end());
    do {
        for (int x : a) cout << x << " ";
        cout << "\n";
    } while (next_permutation(a.begin(), a.end()));
}

void genCombinations(const vector<int>& a, int k, int idx, vector<int>& cur) {
    if ((int)cur.size() == k) {
        for (int x : cur) cout << x << " ";
        cout << "\n";
        return;
    }
    for (int i = idx; i < (int)a.size(); ++i) {
        cur.push_back(a[i]);
        genCombinations(a, k, i + 1, cur);
        cur.pop_back();
    }
}

void genSubsets(const vector<int>& a) {
    int n = a.size();
    for (int mask = 0; mask < (1 << n); ++mask) {
        cout << "{ ";
        for (int i = 0; i < n; ++i)
            if (mask & (1 << i)) cout << a[i] << " ";
        cout << "}\n";
    }
}

int main() {
    vector<int> a = {1, 2, 3}, cur;
    cout << "Subsets:\n"; genSubsets(a);
    cout << "Combinations (k=2):\n"; genCombinations(a, 2, 0, cur);
    cout << "Permutations:\n"; genPermutations(a);
}