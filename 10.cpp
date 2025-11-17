#include <bits/stdc++.h>
using namespace std;

// Returns a vector with a Hamiltonian path (0-based vertex indices) if one exists,
// otherwise returns an empty vector.
vector<int> findHamiltonianPath(int n, const vector<vector<int>>& adj) {
    if (n == 0) return {};

    int FULL = (1 << n) - 1;
    vector<vector<char>> dp(1 << n, vector<char>(n, 0));
    vector<vector<int>> parent(1 << n, vector<int>(n, -1));

    for (int v = 0; v < n; ++v) {
        dp[1 << v][v] = 1;
        parent[1 << v][v] = -1;
    }

    for (int mask = 1; mask <= FULL; ++mask) {
        for (int end = 0; end < n; ++end) {
            if (!dp[mask][end]) continue;
            if (mask == FULL) {
                // found a full mask ending at `end`
                vector<int> path;
                int cur = end;
                int curMask = mask;
                while (cur != -1) {
                    path.push_back(cur);
                    int p = parent[curMask][cur];
                    curMask ^= (1 << cur);
                    cur = p;
                }
                reverse(path.begin(), path.end());
                return path;
            }
            for (int nb : adj[end]) {
                if (mask & (1 << nb)) continue;
                int nm = mask | (1 << nb);
                if (!dp[nm][nb]) {
                    dp[nm][nb] = 1;
                    parent[nm][nb] = end;
                }
            }
        }
    }

    return {};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    // Input:
    // n m
    // m lines: u v   (1-based vertices of an undirected edge)
    if (!(cin >> n >> m)) return 0;
    vector<vector<int>> adj(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        if (u >= 0 && u < n && v >= 0 && v < n) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
    }

    vector<int> path = findHamiltonianPath(n, adj);
    if (path.empty()) {
        cout << "No Hamiltonian Path\n";
        return 0;
    }

    cout << "Hamiltonian Path (1-based):\n";
    for (size_t i = 0; i < path.size(); ++i) {
        if (i) cout << ' ';
        cout << (path[i] + 1);
    }
    cout << '\n';
    return 0;
}
