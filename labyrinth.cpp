#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>
#include <utility>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<string> grid(n);

    int sr, sc, er, ec;

    for (int i = 0; i < n; i++) {
        cin >> grid[i];

        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 'A') {
                sr = i;
                sc = j;
            }

            if (grid[i][j] == 'B') {
                er = i;
                ec = j;
            }
        }
    }

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};
    string moves = "UDLR";

    vector<vector<bool>> visited(n, vector<bool>(m, false));
    vector<vector<int>> parent(n, vector<int>(m, -1));

    queue<pair<int, int>> q;

    q.push({sr, sc});
    visited[sr][sc] = true;

    while (!q.empty()) {
        int r = q.front().first;
        int c = q.front().second;
        q.pop();

        if (r == er && c == ec) {
            break;
        }

        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d];
            int nc = c + dc[d];

            if (nr >= 0 && nr < n &&
                nc >= 0 && nc < m &&
                grid[nr][nc] != '#' &&
                !visited[nr][nc]) {

                visited[nr][nc] = true;
                parent[nr][nc] = d;
                q.push({nr, nc});
            }
        }
    }

    if (!visited[er][ec]) {
        cout << "NO" << endl;
        return 0;
    }

    string path = "";

    int r = er;
    int c = ec;

    while (r != sr || c != sc) {
        int d = parent[r][c];

        path += moves[d];

        r -= dr[d];
        c -= dc[d];
    }

    reverse(path.begin(), path.end());

    cout << "YES" << endl;
    cout << path.size() << endl;
    cout << path << endl;

    return 0;
}
