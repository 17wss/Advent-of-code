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
