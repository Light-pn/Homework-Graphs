#include <fstream>
#include <vector>
#include <queue>
#include <utility>
#include <algorithm>
using namespace std;

int n, m;
vector<int> p;
vector<vector<pair<int, int>>> graph;

bool check(int w) {
    vector<int> group(n + 1, -1);

    for (int i = 1; i <= n; i++) {
        if (group[i] != -1) {
            continue;
        }

        queue<int> q;
        q.push(i);
        group[i] = i;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (auto edge : graph[u]) {
                int v = edge.first;
                int width = edge.second;

                if (width >= w && group[v] == -1) {
                    group[v] = i;
                    q.push(v);
                }
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        if (group[i] != group[p[i]]) {
            return false;
        }
    }

    return true;
}

int main() {
    ifstream fin("wormsort.in");
    ofstream fout("wormsort.out");

    fin >> n >> m;

    p.resize(n + 1);
    graph.resize(n + 1);

    bool sorted = true;

    for (int i = 1; i <= n; i++) {
        fin >> p[i];

        if (p[i] != i) {
            sorted = false;
        }
    }

    if (sorted) {
        fout << -1 << endl;
        return 0;
    }

    int high = 0;

    for (int i = 0; i < m; i++) {
        int a, b, w;
        fin >> a >> b >> w;

        graph[a].push_back({b, w});
        graph[b].push_back({a, w});

        high = max(high, w);
    }

    int low = 1;
    int ans = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (check(mid)) {
            ans = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    fout << ans << endl;

    return 0;
}
