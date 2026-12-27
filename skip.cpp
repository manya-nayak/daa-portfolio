#include <iostream>
#include <vector>
#include <cstdlib>
#include <climits>
using namespace std;

struct Node {
    int key;
    vector<Node*> fwd;
    Node(int k, int lvl) : key(k), fwd(lvl + 1, nullptr) {}
};

class SkipList {
    int maxLvl, lvl = 0;
    Node* head;
    int randomLevel() {
        int r = 0;
        while ((rand() & 1) && r < maxLvl) ++r;
        return r;
    }
public:
    SkipList(int ml = 16) : maxLvl(ml), head(new Node(INT_MIN, ml)) {}
    void insert(int key) {
        vector<Node*> upd(maxLvl + 1, nullptr);
        Node* cur = head;
        for (int i = lvl; i >= 0; --i) {
            while (cur->fwd[i] && cur->fwd[i]->key < key) cur = cur->fwd[i];
            upd[i] = cur;
        }
        int nl = randomLevel();
        if (nl > lvl) {
            for (int i = lvl + 1; i <= nl; ++i) upd[i] = head;
            lvl = nl;
        }
        Node* n = new Node(key, nl);
        for (int i = 0; i <= nl; ++i) {
            n->fwd[i] = upd[i]->fwd[i];
            upd[i]->fwd[i] = n;
        }
    }
    bool search(int key) {
        Node* cur = head;
        for (int i = lvl; i >= 0; --i)
            while (cur->fwd[i] && cur->fwd[i]->key < key) cur = cur->fwd[i];
        cur = cur->fwd[0];
        return cur && cur->key == key;
    }
    void erase(int key) {
        vector<Node*> upd(maxLvl + 1, nullptr);
        Node* cur = head;
        for (int i = lvl; i >= 0; --i) {
            while (cur->fwd[i] && cur->fwd[i]->key < key) cur = cur->fwd[i];
            upd[i] = cur;
        }
        cur = cur->fwd[0];
        if (!cur || cur->key != key) return;
        for (int i = 0; i <= lvl && upd[i]->fwd[i] == cur; ++i)
            upd[i]->fwd[i] = cur->fwd[i];
        delete cur;
        while (lvl > 0 && !head->fwd[lvl]) --lvl;
    }
};

int main() {
    SkipList sl;
    sl.insert(10); sl.insert(20); sl.insert(30);
    cout << sl.search(20) << " ";
    sl.erase(20);
    cout << sl.search(20) << "\n";
}