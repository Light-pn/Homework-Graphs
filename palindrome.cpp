#include <iostream>
#include <vector>
#include <queue>
#include <utility>
#include <algorithm>
#include <climits>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, char>>> graph(n + 1);
    vector<vector<bool>> adj(n + 1, vector<bool>(n + 1, false));

    for (int i = 0; i < m; i++) {
        int a, b;
        char c;
        cin >> a >> b >> c;

        graph[a].push_back({b, c});
        graph[b].push_back({a, c});

        adj[a][b] = true;
        adj[b][a] = true;
    }

    vector<vector<int>> dist(n + 1, vector<int>(n + 1, -1));

    queue<pair<int, int>> q;

    q.push({1, n});
    dist[1][n] = 0;

    int ans = INT_MAX;

    while (!q.empty()) {
        int u = q.front().first;
        int v = q.front().second;
        q.pop();

        int d = dist[u][v];

        if (u == v) {
            ans = min(ans, 2 * d);
        }

        if (adj[u][v]) {
            ans = min(ans, 2 * d + 1);
        }

        for (auto a : graph[u]) {
            for (auto b : graph[v]) {
                int x = a.first;
                int y = b.first;

                if (a.second == b.second && dist[x][y] == -1) {
                    dist[x][y] = d + 1;
                    q.push({x, y});
                }
            }
        }
    }

    if (ans == INT_MAX) {
        cout << -1 << endl;
    } else {
        cout << ans << endl;
    }

    return 0;
}
