#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int x) : val(x), left(nullptr), right(nullptr) {}
};

int leftHeight(Node* root) {
    int h = 0;
    while (root) {
        h++;
        root = root->left;
    }
    return h;
}

int rightHeight(Node* root) {
    int h = 0;
    while (root) {
        h++;
        root = root->right;
    }
    return h;
}

int countNodes(Node* root) {
    if (!root) return 0;
    int lh = leftHeight(root);
    int rh = rightHeight(root);

    if (lh == rh) return (1 << lh) - 1; 
    return 1 + countNodes(root->left) + countNodes(root->right);
}

int main() {
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);
    root->right->left = new Node(6);

    cout << countNodes(root) << endl;
    return 0;
}
