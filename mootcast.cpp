#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> graph;
vector<bool> visited;

int dfs(int cow) {
    visited[cow] = true;
    int count = 1;

    for (int next : graph[cow]) {
        if (!visited[next]) {
            count += dfs(next);
        }
    }

    return count;
}

int main() {
    ifstream fin("moocast.in");
    ofstream fout("moocast.out");

    int n;
    fin >> n;

    vector<long long> x(n), y(n), p(n);

    for (int i = 0; i < n; i++) {
        fin >> x[i] >> y[i] >> p[i];
    }

    graph.resize(n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            long long dx = x[i] - x[j];
            long long dy = y[i] - y[j];

            if (i != j &&
                dx * dx + dy * dy <= p[i] * p[i]) {
                graph[i].push_back(j);
            }
        }
    }

    int answer = 0;

    for (int i = 0; i < n; i++) {
        visited.assign(n, false);

        int reached = dfs(i);

        answer = max(answer, reached);
    }

    fout << answer << endl;

    return 0;
}
