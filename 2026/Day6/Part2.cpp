#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <queue>
#include <utility>

using namespace std;

const int MAX = 1e5;
vector<int> indegree(MAX, 0);
vector<vector<int>> adj(MAX);

int dis(int a, int b) {
    if (a == b) return 0;
    queue<pair<int, int>> st;
    vector<int> visited(MAX, 0);
    visited[a] = 1;
    st.push({a, 0});
    while (!st.empty()) {
        auto [c, d] = st.front();
        st.pop();
        for (int p : adj[c]) {
            if (visited[p]) continue;
            if (p == b) return d + 1;
            visited[p] = 1;
            st.push({p, d + 1});
        }
    }
    return -1;
}

pair<int, int> local_coord(int u, int c0, int c1) {

    int side = dis(c0, c1);
    int d0 = dis(c0, u);
    int d1 = dis(c1, u);
    int r = (d0 + d1 - side) / 2;
    int c = (d0 - d1 + side) / 2;
    return {r, c};
}

int main() {
    ifstream fin("input");
    if (!fin) {
        cerr << "Failed to open input\n";
        return 1;
    }

    string s;
    while (fin >> s) {
        size_t idx = s.find('-');
        int a = stoi(s.substr(0, idx));
        s = s.substr(idx + 1);
        stringstream ss(s);
        string token;
        while (getline(ss, token, ',')) {
            int t = stoi(token);
            indegree[a]++;
            indegree[t]++;
            adj[a].push_back(t);
            adj[t].push_back(a);
        }
    }

    // 1. Find the 4 corners (degree == 2) and pick two adjacent corners c0, c1
    vector<int> corners;
    for (int i = 0; i < MAX; i++) {
        if (indegree[i] == 2) corners.push_back(i);
    }

    int c0 = corners[0];    //(0, 0)
    int c1 = -1;            //(0 , side)
    int side = 1e9; // N - 1
    for (int i = 1; i < (int)corners.size(); i++) {
        int d = dis(c0, corners[i]);
        if (d < side) {
            side = d;
            c1 = corners[i];
        }
    }

    auto p1 = local_coord(1, c0, c1);
    auto p2 = local_coord(2, c0, c1);
    auto p3 = local_coord(3, c0, c1);

    pair<int, int> q1 = {47, 30};
    pair<int, int> q2 = {29, 59};
    pair<int, int> q3 = {56, 35};

    int u1r = p2.first - p1.first,  u1c = p2.second - p1.second;
    int u2r = p3.first - p1.first,  u2c = p3.second - p1.second;

    int v1x = q2.first - q1.first,  v1y = q2.second - q1.second;
    int v2x = q3.first - q1.first,  v2y = q3.second - q1.second;

    int det = u1r * u2c - u2r * u1c;


    int m00 = (v1x * u2c - v2x * u1c) / det;
    int m01 = (-v1x * u2r + v2x * u1r) / det;
    int m10 = (v1y * u2c - v2y * u1c) / det;
    int m11 = (-v1y * u2r + v2y * u1r) / det;


    auto transform = [&](pair<int, int> p) -> pair<int, int> {
        int dr = p.first - p1.first;
        int dc = p.second - p1.second;
        int x = q1.first + m00 * dr + m01 * dc;
        int y = q1.second + m10 * dr + m11 * dc;
        return {x, y};
    };



    auto p2026 = local_coord(2026, c0, c1);
    auto ans = transform(p2026);

    cout<< ans.first << "," << ans.second << "\n";
    return 0;
}
