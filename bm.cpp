#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> boyerMoore(const string& txt, const string& pat) {
    int n = txt.size(), m = pat.size();
    vector<int> bad(256, -1), res;
    for (int i = 0; i < m; ++i) bad[(unsigned char)pat[i]] = i;
    int s = 0;
    while (s <= n - m) {
        int j = m - 1;
        while (j >= 0 && pat[j] == txt[s + j]) --j;
        if (j < 0) {
            res.push_back(s);
            s += (s + m < n) ? m - bad[(unsigned char)txt[s + m]] : 1;
        } else {
            s += max(1, j - bad[(unsigned char)txt[s + j]]);
        }
    }
    return res;
}

int main() {
    string txt = "ABAAABCDABC", pat = "ABC";
    for (int idx : boyerMoore(txt, pat)) cout << "Found at " << idx << "\n";
}