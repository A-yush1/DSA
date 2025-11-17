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

public:
    SkipList(int maxLevel = 16, double p = 0.5)
        : maxLevel(maxLevel), p(p) {
        header = new SkipNode(INT_MIN, maxLevel);
    }

    int countLevels() {
        int levelCount = 0;
        for (int i = maxLevel - 1; i >= 0; --i) {
            if (header->forward[i] != nullptr) {
                levelCount = i + 1;
                break;
            }
        }
        return levelCount == 0 ? 1 : levelCount;
    }

    void insertDummyLevelNode(int value, int level) {
        // Only for demonstration (not full insert logic)
        header->forward[level] = new SkipNode(value, level + 1);
    }
};

int main() {
    SkipList sl(8);

    sl.insertDummyLevelNode(10, 0);
    sl.insertDummyLevelNode(20, 1);
    sl.insertDummyLevelNode(30, 2);

    cout << "Current levels: " << sl.countLevels() << "\n";
    return 0;
}
