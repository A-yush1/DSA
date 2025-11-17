#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct TreeNode {
    ll val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(ll x) : val(x), left(nullptr), right(nullptr) {}
};

TreeNode* buildFromLevelOrder(const vector<ll>& vals, ll SENTINEL = INT_MIN) {
    if (vals.empty()) return nullptr;
    if (vals[0] == SENTINEL) return nullptr;
    TreeNode* root = new TreeNode(vals[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t idx = 1;
    while (!q.empty() && idx < vals.size()) {
        TreeNode* cur = q.front(); q.pop();
        if (idx < vals.size()) {
            if (vals[idx] != SENTINEL) {
                cur->left = new TreeNode(vals[idx]);
                q.push(cur->left);
            }
            idx++;
        }
        if (idx < vals.size()) {
            if (vals[idx] != SENTINEL) {
                cur->right = new TreeNode(vals[idx]);
                q.push(cur->right);
            }
            idx++;
        }
    }
    return root;
}

struct SubtreeInfo {
    bool isBST;
    ll minVal;
    ll maxVal;
    ll sum;
    SubtreeInfo(bool b, ll mn, ll mx, ll s) : isBST(b), minVal(mn), maxVal(mx), sum(s) {}
};

ll globalMaxBSTSum = LLONG_MIN;

SubtreeInfo dfs(TreeNode* node) {
    if (!node) return SubtreeInfo(true, LLONG_MAX, LLONG_MIN, 0);

    SubtreeInfo L = dfs(node->left);
    SubtreeInfo R = dfs(node->right);

    if (L.isBST && R.isBST && node->val > L.maxVal && node->val < R.minVal) {
        ll currSum = node->val + L.sum + R.sum;
        globalMaxBSTSum = max(globalMaxBSTSum, currSum);
        ll currMin = min(L.minVal, node->val);
        ll currMax = max(R.maxVal, node->val);
        return SubtreeInfo(true, currMin, currMax, currSum);
    } 
    return SubtreeInfo(false, LLONG_MIN, LLONG_MAX, 0);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<ll> vals(n);
    for (int i = 0; i < n; ++i) cin >> vals[i];

    const ll SENTINEL = INT_MIN;
    TreeNode* root = buildFromLevelOrder(vals, SENTINEL);

    if (!root) {
        cout << 0 << '\n';
        return 0;
    }

    dfs(root);
    if (globalMaxBSTSum == LLONG_MIN) globalMaxBSTSum = 0;
    cout << globalMaxBSTSum << '\n';
    return 0;
}
