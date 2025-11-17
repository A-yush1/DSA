#include <bits/stdc++.h>
using namespace std;

struct FNode {
    int key;
    int degree;
    bool mark;
    FNode *parent;
    FNode *child;
    FNode *left;
    FNode *right;
    FNode(int k) : key(k), degree(0), mark(false), parent(nullptr), child(nullptr) {
        left = right = this;
    }
};

class FibonacciHeap {
    FNode* minNode;
    size_t n; // number of nodes

    static void linkTrees(FNode* y, FNode* x) {
        // remove y from root list
        y->left->right = y->right;
        y->right->left = y->left;
        // make y a child of x
        y->parent = x;
        if (!x->child) {
            x->child = y;
            y->left = y->right = y;
        } else {
            y->right = x->child;
            y->left = x->child->left;
            x->child->left->right = y;
            x->child->left = y;
        }
        x->degree++;
        y->mark = false;
    }

    static void addToRootList(FNode* &minPtr, FNode* node) {
        if (!minPtr) {
            minPtr = node;
            node->left = node->right = node;
        } else {
            node->right = minPtr;
            node->left = minPtr->left;
            minPtr->left->right = node;
            minPtr->left = node;
            if (node->key < minPtr->key) minPtr = node;
        }
    }

    static void removeFromRootList(FNode* &minPtr, FNode* node) {
        if (node->right == node) {
            minPtr = nullptr;
        } else {
            node->left->right = node->right;
            node->right->left = node->left;
            if (minPtr == node) minPtr = node->right;
        }
        node->left = node->right = node;
    }

    void consolidate() {
        if (!minNode) return;
        size_t maxDegree = static_cast<size_t>(floor(log2(max<size_t>(1, n))) + 2);
        vector<FNode*> A(maxDegree + 5, nullptr);

        // gather root list nodes first
        vector<FNode*> roots;
        FNode* cur = minNode;
        if (cur) {
            do {
                roots.push_back(cur);
                cur = cur->right;
            } while (cur != minNode);
        }

        for (FNode* w : roots) {
            FNode* x = w;
            size_t d = x->degree;
            while (d < A.size() && A[d]) {
                FNode* y = A[d];
                if (x->key > y->key) swap(x, y);
                linkTrees(y, x);
                A[d] = nullptr;
                d = ++x->degree;
            }
            if (d >= A.size()) A.resize(d + 5, nullptr);
            A[d] = x;
        }

        minNode = nullptr;
        for (FNode* node : A) {
            if (!node) continue;
            node->left = node->right = node;
            node->parent = nullptr;
            node->mark = false;
            addToRootList(minNode, node);
        }
    }

public:
    FibonacciHeap() : minNode(nullptr), n(0) {}

    bool isEmpty() const { return minNode == nullptr; }

    void insert(int key) {
        FNode* node = new FNode(key);
        addToRootList(minNode, node);
        n++;
    }

    int findMin() const {
        if (!minNode) return INT_MIN;
        return minNode->key;
    }

    int deleteMin() {
        if (!minNode) return INT_MIN;
        FNode* z = minNode;
        // move children of z to root list
        if (z->child) {
            vector<FNode*> children;
            FNode* c = z->child;
            do {
                children.push_back(c);
                c = c->right;
            } while (c != z->child);

            for (FNode* child : children) {
                // remove parent pointer, add to root list
                child->parent = nullptr;
                child->mark = false;
                child->left->right = child->right;
                child->right->left = child->left;
                child->left = child->right = child;
                addToRootList(minNode, child);
            }
            z->child = nullptr;
        }

        // remove z from root list
        removeFromRootList(minNode, z);
        n--;

        // if after removing z heap is non-empty, consolidate
        if (minNode) consolidate();

        int ret = z->key;
        delete z;
        return ret;
    }

    void merge(FibonacciHeap &other) {
        if (!other.minNode) return;
        if (!minNode) {
            minNode = other.minNode;
            n = other.n;
            other.minNode = nullptr;
            other.n = 0;
            return;
        }
        // concatenate root lists: splice other into this
        FNode* a = minNode;
        FNode* b = other.minNode;

        FNode* a_right = a->right;
        FNode* b_left = b->left;

        a->right = b;
        b->left = a;
        a_right->left = b_left;
        b_left->right = a_right;

        if (b->key < a->key) minNode = b;
        n += other.n;

        other.minNode = nullptr;
        other.n = 0;
    }

    // optional utility: free all nodes (used in destructor)
    void clearAll() {
        if (!minNode) return;
        // perform a traversal of all nodes via BFS-like using stacks to avoid recursion
        unordered_set<FNode*> visited;
        vector<FNode*> stack;
        FNode* start = minNode;
        FNode* cur = start;
        do { stack.push_back(cur); cur = cur->right; } while (cur != start);

        while (!stack.empty()) {
            FNode* node = stack.back(); stack.pop_back();
            if (visited.count(node)) continue;
            visited.insert(node);
            if (node->child) {
                FNode* c = node->child;
                FNode* t = c;
                do {
                    if (!visited.count(t)) stack.push_back(t);
                    t = t->right;
                } while (t != c);
            }
            // add siblings only if not in root list traversal (they will be discovered via root list)
            // but to be safe, check right pointer too
            if (node->right && !visited.count(node->right)) stack.push_back(node->right);
            if (node->left && !visited.count(node->left)) stack.push_back(node->left);
            delete node;
        }
        minNode = nullptr;
        n = 0;
    }

    ~FibonacciHeap() {
        // freeing all nodes robustly
        if (!minNode) return;
        // collect root list nodes first
        vector<FNode*> roots;
        FNode* cur = minNode;
        do { roots.push_back(cur); cur = cur->right; } while (cur != minNode);

        unordered_set<FNode*> all;
        // traverse each tree rooted at roots[i]
        for (FNode* r : roots) {
            stack<FNode*> st;
            st.push(r);
            while (!st.empty()) {
                FNode* x = st.top(); st.pop();
                if (all.count(x)) continue;
                all.insert(x);
                if (x->child) {
                    FNode* c = x->child;
                    FNode* t = c;
                    do {
                        if (!all.count(t)) st.push(t);
                        t = t->right;
                    } while (t != c);
                }
                if (x->right && !all.count(x->right)) st.push(x->right);
            }
        }
        for (FNode* p : all) delete p;
    }
};


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    FibonacciHeap H1;
    H1.insert(10);
    H1.insert(3);
    H1.insert(7);
    H1.insert(21);
    cout << "H1 min: " << H1.findMin() << "\n";

    FibonacciHeap H2;
    H2.insert(6);
    H2.insert(15);
    H2.insert(1);
    cout << "H2 min: " << H2.findMin() << "\n";

    H1.merge(H2);
    cout << "After merge, H1 min: " << H1.findMin() << "\n";

    int m = H1.deleteMin();
    cout << "deleteMin returned: " << m << "\n";
    cout << "New min: " << H1.findMin() << "\n";

    H1.insert(2);
    cout << "Inserted 2, min now: " << H1.findMin() << "\n";

    return 0;
}
