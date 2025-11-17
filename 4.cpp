#include <bits/stdc++.h>
using namespace std;

struct SkipNode {
    int val;
    vector<SkipNode*> forward;
    SkipNode(int v, int level) : val(v), forward(level, nullptr) {}
};

class SkipList {
    int maxLevel;
    double p;
    SkipNode* header;
    mt19937 rng;
    uniform_real_distribution<double> dist;
public:
    SkipList(int maxLevel = 16, double p = 0.5)
        : maxLevel(maxLevel), p(p), rng((uint32_t)chrono::high_resolution_clock::now().time_since_epoch().count()), dist(0.0, 1.0)
    {
        header = new SkipNode(INT_MIN, maxLevel);
    }

    int randomLevel() {
        int lvl = 1;
        while (lvl < maxLevel && dist(rng) < p) ++lvl;
        return lvl;
    }

    void insert(int value) {
        vector<SkipNode*> update(maxLevel, nullptr);
        SkipNode* x = header;
        for (int i = maxLevel - 1; i >= 0; --i) {
            while (x->forward[i] && x->forward[i]->val < value) x = x->forward[i];
            update[i] = x;
        }
        x = x->forward[0];
        if (x && x->val == value) return;
        int lvl = randomLevel();
        SkipNode* newNode = new SkipNode(value, lvl);
        for (int i = 0; i < lvl; ++i) {
            newNode->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = newNode;
        }
    }

    bool search(int value) {
        SkipNode* x = header;
        for (int i = maxLevel - 1; i >= 0; --i) {
            while (x->forward[i] && x->forward[i]->val < value) x = x->forward[i];
        }
        x = x->forward[0];
        return x && x->val == value;
    }

    ~SkipList() {
        SkipNode* cur = header;
        while (cur) {
            SkipNode* nxt = cur->forward[0];
            delete cur;
            cur = nxt;
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    SkipList sl(16, 0.5);
    vector<int> vals = {3, 6, 7, 9, 12, 19, 17, 26, 21, 25};
    for (int v : vals) sl.insert(v);

    cout << boolalpha;
    cout << "search 19: " << sl.search(19) << "\n";
    cout << "search 15: " << sl.search(15) << "\n";
    cout << "search 3: " << sl.search(3) << "\n";
    cout << "search 26: " << sl.search(26) << "\n";

    return 0;
}
