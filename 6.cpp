#include <bits/stdc++.h>
using namespace std;

struct SkipNode {
    int val;
    vector<SkipNode*> forward;
    bool marked;
    SkipNode(int v, int level) : val(v), forward(level, nullptr), marked(false) {}
};

class SkipList {
    int maxLevel;
    double p;
    SkipNode* header;

    int randomLevel() {
        int lvl = 1;
        while (lvl < maxLevel && ((double)rand() / RAND_MAX) < p) ++lvl;
        return lvl;
    }

public:
    SkipList(int maxLevel_ = 16, double p_ = 0.5) : maxLevel(maxLevel_), p(p_) {
        srand((unsigned)time(nullptr));
        header = new SkipNode(INT_MIN, maxLevel);
    }

    ~SkipList() {
        SkipNode* cur = header;
        while (cur) {
            SkipNode* nxt = cur->forward[0];
            delete cur;
            cur = nxt;
        }
    }

    void insert(int value) {
        vector<SkipNode*> update(maxLevel, nullptr);
        SkipNode* x = header;
        for (int i = maxLevel - 1; i >= 0; --i) {
            while (x->forward[i] && x->forward[i]->val < value) x = x->forward[i];
            update[i] = x;
        }
        x = x->forward[0];
        if (x && x->val == value) {
            if (x->marked) x->marked = false;
            return;
        }
        int lvl = randomLevel();
        SkipNode* node = new SkipNode(value, lvl);
        for (int i = 0; i < lvl; ++i) {
            node->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = node;
        }
    }

    bool search(int value) {
        SkipNode* x = header;
        for (int i = maxLevel - 1; i >= 0; --i) {
            while (x->forward[i] && x->forward[i]->val < value) x = x->forward[i];
        }
        x = x->forward[0];
        return x && x->val == value && !x->marked;
    }

    bool lazyDelete(int value) {
        SkipNode* x = header;
        for (int i = maxLevel - 1; i >= 0; --i) {
            while (x->forward[i] && x->forward[i]->val < value) x = x->forward[i];
        }
        x = x->forward[0];
        if (x && x->val == value && !x->marked) {
            x->marked = true;
            return true;
        }
        return false;
    }

    void cleanup() {
        vector<SkipNode*> to_delete;
        for (int lvl = maxLevel - 1; lvl >= 0; --lvl) {
            SkipNode* prev = header;
            SkipNode* cur = header->forward[lvl];
            while (cur) {
                if (cur->marked) {
                    prev->forward[lvl] = cur->forward[lvl];
                    if (lvl == 0) to_delete.push_back(cur);
                    cur = prev->forward[lvl];
                } else {
                    prev = cur;
                    cur = cur->forward[lvl];
                }
            }
        }
        for (SkipNode* n : to_delete) delete n;
    }

    void printLevel0() {
        SkipNode* cur = header->forward[0];
        while (cur) {
            if (cur->marked) cout << "(" << cur->val << "*) ";
            else cout << cur->val << " ";
            cur = cur->forward[0];
        }
        cout << "\n";
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    SkipList sl(8, 0.5);
    vector<int> vals = {3,6,7,9,12,19,17,26,21,25};
    for (int v : vals) sl.insert(v);

    cout << "Before: ";
    sl.printLevel0();

    sl.lazyDelete(19);
    sl.lazyDelete(7);
    cout << "After lazy delete: ";
    sl.printLevel0();

    cout << boolalpha;
    cout << "search 19: " << sl.search(19) << "\n";
    cout << "search 12: " << sl.search(12) << "\n";

    sl.cleanup();
    cout << "After cleanup: ";
    sl.printLevel0();

    sl.insert(19);
    cout << "After reinserting 19: ";
    sl.printLevel0();

    return 0;
}
