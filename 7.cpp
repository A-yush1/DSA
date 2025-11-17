#include <bits/stdc++.h>
using namespace std;

struct BNode {
    int key;
    int degree;
    BNode* parent;
    BNode* child;
    BNode* sibling;
    BNode(int k) : key(k), degree(0), parent(nullptr), child(nullptr), sibling(nullptr) {}
};

class BinomialHeap {
    BNode* head;

    static BNode* mergeRootLists(BNode* a, BNode* b) {
        if (!a) return b;
        if (!b) return a;
        BNode* res = nullptr;
        BNode** tail = &res;
        while (a && b) {
            if (a->degree <= b->degree) {
                *tail = a;
                a = a->sibling;
            } else {
                *tail = b;
                b = b->sibling;
            }
            tail = &((*tail)->sibling);
        }
        *tail = a ? a : b;
        return res;
    }

    static void linkTrees(BNode* y, BNode* z) {
        y->parent = z;
        y->sibling = z->child;
        z->child = y;
        z->degree += 1;
    }

    static BNode* unionHeaps(BNode* h1, BNode* h2) {
        BNode* newHead = mergeRootLists(h1, h2);
        if (!newHead) return nullptr;
        BNode* prev = nullptr;
        BNode* curr = newHead;
        BNode* next = curr->sibling;
        while (next) {
            if (curr->degree != next->degree || (next->sibling && next->sibling->degree == curr->degree)) {
                prev = curr;
                curr = next;
            } else {
                if (curr->key <= next->key) {
                    curr->sibling = next->sibling;
                    linkTrees(next, curr);
                } else {
                    if (!prev) newHead = next;
                    else prev->sibling = next;
                    linkTrees(curr, next);
                    curr = next;
                }
            }
            next = curr->sibling;
        }
        return newHead;
    }

public:
    BinomialHeap() : head(nullptr) {}

    bool isEmpty() const { return head == nullptr; }

    void insert(int key) {
        BinomialHeap h;
        h.head = new BNode(key);
        merge(h);
    }

    int getMin() const {
        if (!head) return INT_MIN;
        BNode* cur = head;
        int minKey = INT_MAX;
        while (cur) {
            minKey = min(minKey, cur->key);
            cur = cur->sibling;
        }
        return (minKey == INT_MAX) ? INT_MIN : minKey;
    }

    void merge(BinomialHeap &other) {
        head = unionHeaps(head, other.head);
        other.head = nullptr;
    }

    void deleteMin() {
        if (!head) return;
        BNode* prevMin = nullptr;
        BNode* minNode = head;
        BNode* prev = nullptr;
        BNode* cur = head;
        int minKey = cur->key;
        while (cur) {
            if (cur->key < minKey) {
                minKey = cur->key;
                prevMin = prev;
                minNode = cur;
            }
            prev = cur;
            cur = cur->sibling;
        }
        if (!minNode) return;
        if (!prevMin) head = minNode->sibling;
        else prevMin->sibling = minNode->sibling;

        BNode* child = minNode->child;
        BNode* rev = nullptr;
        while (child) {
            BNode* next = child->sibling;
            child->sibling = rev;
            child->parent = nullptr;
            rev = child;
            child = next;
        }
        BinomialHeap tmp;
        tmp.head = rev;
        merge(tmp);
        delete minNode;
    }

    void traverseLevelOrderPrint() const {
        vector<BNode*> roots;
        for (BNode* r = head; r; r = r->sibling) roots.push_back(r);
        for (BNode* r : roots) {
            cout << "B" << r->degree << "-root:" << r->key << " -> ";
            queue<BNode*> q;
            if (r->child) q.push(r->child);
            while (!q.empty()) {
                BNode* x = q.front(); q.pop();
                cout << x->key << " ";
                for (BNode* c = x->child; c; c = c->sibling) q.push(c);
            }
            cout << "\n";
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    BinomialHeap h1;
    h1.insert(10);
    h1.insert(3);
    h1.insert(7);
    h1.insert(21);

    BinomialHeap h2;
    h2.insert(6);
    h2.insert(15);
    h2.insert(1);

    cout << "Heap1 min: " << h1.getMin() << "\n";
    cout << "Heap2 min: " << h2.getMin() << "\n";

    h1.merge(h2);
    cout << "After merge, Heap1 min: " << h1.getMin() << "\n";

    h1.deleteMin();
    cout << "After deleteMin, Heap1 min: " << h1.getMin() << "\n";

    return 0;
}
