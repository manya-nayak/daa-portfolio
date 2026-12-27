#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool dfs(int u, const vector<vector<int>>& adj, vector<int>& state, vector<int>& order) {
    state[u] = 1; // visiting
    for (int v : adj[u]) {
        if (state[v] == 1) return false; // back-edge => cycle
        if (state[v] == 0 && !dfs(v, adj, state, order)) return false;
    }
    state[u] = 2; // visited
    order.push_back(u);
    return true;
}

int main() {
    int V = 6;
    vector<vector<int>> adj(V);
    adj[5] = {2, 0}; adj[4] = {0, 1}; adj[2] = {3}; adj[3] = {1};
    vector<int> state(V, 0), order;
    bool ok = true;
    for (int i = 0; i < V && ok; ++i)
        if (state[i] == 0) ok = dfs(i, adj, state, order);
    if (!ok) cout << "Cycle detected!\n";
    else {
        reverse(order.begin(), order.end());
        for (int u : order) cout << u << " ";
        cout << "\n";
    }
}