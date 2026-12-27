#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int n = 4, bestCost = INT_MAX;
vector<vector<int>> cost = {
    {0, 10, 15, 20},
    {10, 0, 35, 25},
    {15, 35, 0, 30},
    {20, 25, 30, 0}
};
vector<int> bestPath, curPath;
vector<bool> vis;

void tspBB(int u, int cnt, int curCost) {
    if (cnt == n) {
        if (cost[u][0] > 0 && curCost + cost[u][0] < bestCost) {
            bestCost = curCost + cost[u][0];
            bestPath = curPath;
        }
        return;
    }
    for (int v = 0; v < n; ++v) {
        if (!vis[v] && cost[u][v] > 0) {
            int nextCost = curCost + cost[u][v];
            if (nextCost < bestCost) { // Prune if already >= bestCost
                vis[v] = true;
                curPath.push_back(v);
                tspBB(v, cnt + 1, nextCost);
                curPath.pop_back();
                vis[v] = false;
            }
        }
    }
}

int main() {
    vis.assign(n, false);
    vis[0] = true; curPath.push_back(0);
    tspBB(0, 1, 0);
    cout << "Optimal Cost: " << bestCost << "\nPath: ";
    for (int c : bestPath) cout << c << " -> ";
    cout << "0\n";
}