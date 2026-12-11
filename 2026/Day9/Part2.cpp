#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <queue>
using namespace std;

const vector<pair<int, int>> dirs = {
    {-1, 0}, // top
    {1, 0},  // down
    {0, -1}, // left
    {0, 1}
};

vector<string> grid;
vector<int> parent, sz;
int total_traces = 0;

int find_set(int x) {
    while (parent[x] != x) x = parent[x];
    return x;
}

char find_char(int x, int y){
    int rows = grid.size();
    int cols = rows > 0 ? grid[0].size() : 0;

    vector<char> neighbors;
    for (auto d : dirs) {
        int nx = x + d.first;
        int ny = y + d.second;
        if (nx < 0 || nx >= rows || ny < 0 || ny >= cols) {
            neighbors.push_back('#');
        } else {
            neighbors.push_back(grid[nx][ny]);
        }
    }

    char t = neighbors[0];
    char d = neighbors[1];
    char l = neighbors[2];
    char r = neighbors[3];

    int state = 0;
    int cnt = 0;
    int k1 = count(neighbors.begin(), neighbors.end(), '.');
    if (t != 'J' && t != '#' && t != '-' && t != 'L' && t != '.') {
        state |= (1 << 0); // top
        cnt++;
    }
    if (d != '-' && d != 'F' && d != '#' && d != '7' && d != '.') {
        state |= (1 << 1); // down
        cnt++;
    }
    if (l != 'J' && l != '#' && l != '|' && l != '7' && l != '.') {
        state |= (1 << 2); // left
        cnt++;
    }
    if (r != '#' && r != 'F' && r != '|' && r != 'L' && r != '.') {
        state |= (1 << 3); // right
        cnt++;
    }

    if(k1 == 3) return '.';

    auto has = [&](int mask) { return (state & mask) == mask; };
    if(cnt == 2){
        if (has((1 << 0) | (1 << 1))) return '|'; // top, down
        if (has((1 << 2) | (1 << 3))) return '-'; // left, right
        if (has((1 << 0) | (1 << 2))) return 'J'; // top, left
        if (has((1 << 3) | (1 << 1))) return 'F'; // right, down
        if (has((1 << 1) | (1 << 2))) return '7'; // down, left
        if (has((1 << 3) | (1 << 0))) return 'L'; // right, top
    }
    
    else if(cnt == 1 && k1 == 1){
        for (int i = 0; i < 4; i++) {
            if (neighbors[i] == '.') state |= (1 << i);
        }
        if (has((1 << 0) | (1 << 1))) return '|'; // top, down
        if (has((1 << 2) | (1 << 3))) return '-'; // left, right
        if (has((1 << 0) | (1 << 2))) return 'J'; // top, left
        if (has((1 << 3) | (1 << 1))) return 'F'; // right, down
        if (has((1 << 1) | (1 << 2))) return '7'; // down, left
        if (has((1 << 3) | (1 << 0))) return 'L'; // right, top
    }

    else if(cnt == 0 && k1 == 2){
        for (int i = 0; i < 4; i++) {
            if (neighbors[i] == '.') state |= (1 << i);
        }
        if (has((1 << 0) | (1 << 1))) return '|'; // top, down
        if (has((1 << 2) | (1 << 3))) return '-'; // left, right
        if (has((1 << 0) | (1 << 2))) return 'J'; // top, left
        if (has((1 << 3) | (1 << 1))) return 'F'; // right, down
        if (has((1 << 1) | (1 << 2))) return '7'; // down, left
        if (has((1 << 3) | (1 << 0))) return 'L'; // right, top
    }
        
    return '.';
}

vector<char> valid_chars(int x, int y) {
    static const string conn[4] = {"|F7", "|JL", "-FL", "-J7"}; // t, d, l, r
    static const pair<char, int> pipes[6] = {
        {'|', (1 << 0) | (1 << 1)}, // top, down
        {'-', (1 << 2) | (1 << 3)}, // left, right
        {'J', (1 << 0) | (1 << 2)}, // top, left
        {'F', (1 << 3) | (1 << 1)}, // right, down
        {'7', (1 << 1) | (1 << 2)}, // down, left
        {'L', (1 << 3) | (1 << 0)}, // right, top
    };

    int rows = grid.size();
    int cols = rows > 0 ? grid[0].size() : 0;
    int must_have = 0, must_not = 0;

    for (int i = 0; i < 4; i++) {
        int nx = x + dirs[i].first;
        int ny = y + dirs[i].second;
        char ch = (nx < 0 || nx >= rows || ny < 0 || ny >= cols) ? '#' : grid[nx][ny];
        if (ch == '.') continue;
        if (conn[i].find(ch) != string::npos) must_have |= (1 << i);
        else must_not |= (1 << i);
    }

    vector<char> res;
    for (auto [ch, mask] : pipes) {
        if ((mask & must_have) == must_have && (mask & must_not) == 0) {
            res.push_back(ch);
        }
    }
    return res;
}

bool is_single_loop() {
    int r = grid.size();
    int c = r > 0 ? grid[0].size() : 0;

    int total = 0;
    int sx = -1, sy = -1;
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (grid[i][j] != '#') {
                total++;
                if (sx == -1) { sx = i; sy = j; }
            }
        }
    }
    if (total == 0) return true;

    auto pipe_mask = [](char ch) {
        switch (ch) {
            case '|': return (1 << 0) | (1 << 1); // top, down
            case '-': return (1 << 2) | (1 << 3); // left, right
            case 'J': return (1 << 0) | (1 << 2); // top, left
            case 'F': return (1 << 3) | (1 << 1); // right, down
            case '7': return (1 << 1) | (1 << 2); // down, left
            case 'L': return (1 << 3) | (1 << 0); // right, top
            default:  return 0;
        }
    };

    vector<vector<bool>> vis(r, vector<bool>(c, false));
    queue<pair<int, int>> q;
    vis[sx][sy] = true;
    q.push({sx, sy});
    int reached = 0;

    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        reached++;
        int mask = pipe_mask(grid[x][y]);
        for (int i = 0; i < 4; i++) {
            if (!(mask & (1 << i))) continue;
            int nx = x + dirs[i].first;
            int ny = y + dirs[i].second;
            if (nx >= 0 && nx < r && ny >= 0 && ny < c && !vis[nx][ny] && grid[nx][ny] != '#') {
                vis[nx][ny] = true;
                q.push({nx, ny});
            }
        }
    }

    return reached == total;
}

int pipe_mask(char ch) {
    switch (ch) {
        case '|': return (1 << 0) | (1 << 1); // top, down
        case '-': return (1 << 2) | (1 << 3); // left, right
        case 'J': return (1 << 0) | (1 << 2); // top, left
        case 'F': return (1 << 3) | (1 << 1); // right, down
        case '7': return (1 << 1) | (1 << 2); // down, left
        case 'L': return (1 << 3) | (1 << 0); // right, top
        default:  return 0;
    }
}

bool dfs(int idx) {
    int r = grid.size();
    int c = r > 0 ? grid[0].size() : 0;
    if (idx == r * c) return is_single_loop(); // all cells filled
    int x = idx / c, y = idx % c;
    if (grid[x][y] != '.') return dfs(idx + 1);

    int u = x * c + y;

    for (char ch : valid_chars(x, y)) {
        grid[x][y] = ch;
        int mask = pipe_mask(ch);
        vector<pair<int, int>> undos;
        bool ok = true;

        for (int i = 0; i < 4; i++) {
            if (!(mask & (1 << i))) continue;
            int nx = x + dirs[i].first, ny = y + dirs[i].second;
            if (nx < 0 || nx >= r || ny < 0 || ny >= c) continue;
            if (grid[nx][ny] == '.' || grid[nx][ny] == '#') continue;

            int v = nx * c + ny;
            int ra = find_set(u), rb = find_set(v);
            if (ra == rb) {
                if (sz[ra] < total_traces) { ok = false; break; } // premature ring
            } else {
                if (sz[ra] < sz[rb]) swap(ra, rb);
                undos.push_back({ra, rb});
                parent[rb] = ra;
                sz[ra] += sz[rb];
            }
        }

        if (ok && dfs(idx + 1)) return true;

        for (int i = (int)undos.size() - 1; i >= 0; i--) {
            auto [ra, rb] = undos[i];
            parent[rb] = rb;
            sz[ra] -= sz[rb];
        }
        grid[x][y] = '.';
    }
    return false;
}


int main() {
    ifstream fin("input");
    if (!fin) {
        cerr << "Failed to open input\n";
        return 1;
    }
    string line;
    while (getline(fin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (!line.empty()) {
            grid.push_back(line);
        }
    }

    int r = grid.size();
    int c = r > 0 ? grid[0].size() : 0;

    queue<pair<int, int>> q;
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (grid[i][j] == '.') q.push({i, j});
        }
    }
    
    while(!q.empty()){
        auto p = q.front();
        int x = p.first;
        int y = p.second;
        q.pop();
        if (grid[x][y] != '.') continue;
        vector<pair<int, int>> n;
        for(auto d : dirs){
            int nx = x + d.first;
            int ny = y + d.second;
            if(nx >= 0 && nx < r && ny >= 0 && ny < c && grid[nx][ny] == '.'){
                n.push_back({nx, ny});
            }
        } 
        grid[x][y] = find_char(x, y);
        if(grid[x][y] == '.')continue;
        for(auto p: n){
            q.push(p);
        } 

    }
    parent.resize(r * c);
    sz.assign(r * c, 1);
    total_traces = 0;
    for (int i = 0; i < r * c; i++) parent[i] = i;
    static const int opp[4] = {1, 0, 3, 2};
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (grid[i][j] == '#') continue;
            total_traces++;
            if (grid[i][j] == '.') continue;
            int u = i * c + j, mask = pipe_mask(grid[i][j]);
            for (int d : {1, 3}) { // down, right
                if (!(mask & (1 << d))) continue;
                int ni = i + dirs[d].first, nj = j + dirs[d].second;
                if (ni < r && nj < c && (pipe_mask(grid[ni][nj]) & (1 << opp[d]))) {
                    int v = ni * c + nj;
                    int ra = find_set(u), rb = find_set(v);
                    if (ra != rb) {
                        if (sz[ra] < sz[rb]) swap(ra, rb);
                        parent[rb] = ra;
                        sz[ra] += sz[rb];
                    }
                }
            }
        }
    }

    dfs(0);
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            cout << grid[i][j];
        }
        cout << "\n";
    }

    map<char, long long> cost = {
        {'|', 2},
        {'-', 3},
        {'F', 5},
        {'7', 7},
        {'L', 11},
        {'J', 13}
    };

    long long ans = 0;
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (cost.count(grid[i][j])) {
                ans += cost[grid[i][j]] * (1LL + i + 1000LL * j);
            }
        }
    }
    cout << ans << "\n";
    // Access elements as grid[r][c]
    return 0;
}
