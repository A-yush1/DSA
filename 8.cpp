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

    BNode* searchNodeRecursive(BNode* root, int key) {
        if (!root) return nullptr;
        if (root->key == key) return root;
        BNode* res = searchNodeRecursive(root->child, key);
        if (res) return res;
        return searchNodeRecursive(root->sibling, key);
    }

public:
    BinomialHeap() : head(nullptr) {}

    bool isEmpty() const { return head == nullptr; }

    void insert(int key) {
        BinomialHeap tmp;
        tmp.head = new BNode(key);
        merge(tmp);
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

    BNode* findNode(int key) {
        return searchNodeRecursive(head, key);
    }

    void decreaseKey(BNode* x, int newKey) {
        if (!x || newKey > x->key) return;
        x->key = newKey;
        BNode* parent = x->parent;
        while (parent && x->key < parent->key) {
            swap(x->key, parent->key);
            x = parent;
            parent = x->parent;
        }
    }

    void decreaseKeyValue(int oldKey, int newKey) {
        BNode* x = findNode(oldKey);
        if (!x) return;
        decreaseKey(x, newKey);
    }

    void deleteKey(int key) {
        BNode* x = findNode(key);
        if (!x) return;
        decreaseKey(x, INT_MIN);
        deleteMin();
    }

    void traversePrint() const {
        for (BNode* r = head; r; r = r->sibling) {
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

    BinomialHeap h;
    h.insert(10);
    h.insert(3);
    h.insert(7);
    h.insert(21);
    h.insert(30);
    h.insert(5);

    cout << "Initial heap roots and children:\n";
    h.traversePrint();
    cout << "Min: " << h.getMin() << "\n\n";

    h.decreaseKeyValue(30, 1);
    cout << "After decreaseKey(30 -> 1):\n";
    h.traversePrint();
    cout << "Min: " << h.getMin() << "\n\n";

    h.deleteMin();
    cout << "After deleteMin:\n";
    h.traversePrint();
    cout << "Min: " << h.getMin() << "\n\n";

    h.deleteKey(7);
    cout << "After deleteKey(7):\n";
    h.traversePrint();
    cout << "Min: " << h.getMin() << "\n\n";

    BinomialHeap h2;
    h2.insert(2);
    h2.insert(18);
    cout << "Heap2 before merge:\n";
    h2.traversePrint();

    h.merge(h2);
    cout << "After merge with Heap2:\n";
    h.traversePrint();
    cout << "Min: " << h.getMin() << "\n";

    return 0;
}
