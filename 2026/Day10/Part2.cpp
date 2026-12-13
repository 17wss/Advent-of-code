#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <map>
#include <tuple>
#include <algorithm>
using namespace std;

const vector<pair<int, int>> dirs = {
    {-1, 0}, // U
    {1, 0},  // D
    {0, -1}, // L
    {0, 1}   // R
};

int solve_map(const vector<string>& grid){
    int r = grid.size();
    int c = grid[0].size();

    vector<pair<int, int>> robots;
    for(int i = 0; i < r; i++){
        for(int j = 0; j < c; j++){
            if(grid[i][j] == '@') robots.push_back({i, j});
        }
    }

    int k = robots.size();
    vector<vector<vector<int>>> dist_s(k, vector<vector<int>>(r, vector<int>(c, -1)));
    vector<pair<int, int>> goals(k);

    for(int i = 0; i < k; i++){

        vector<vector<bool>> vis(r, vector<bool>(c, false));
        queue<pair<int, int>> q;
        vis[robots[i].first][robots[i].second] = true;
        q.push(robots[i]);
        while(!q.empty()){
            auto [x, y] = q.front();
            q.pop();
            if(grid[x][y] == 'S') goals[i] = {x, y};
            for(auto [dx, dy] : dirs){
                int nx = x + dx, ny = y + dy;
                if(nx >= 0 && nx < r && ny >= 0 && ny < c && grid[nx][ny] != '#' && !vis[nx][ny]){
                    vis[nx][ny] = true;
                    q.push({nx, ny});
                }
            }
        }

        queue<pair<int, int>> bq;
        dist_s[i][goals[i].first][goals[i].second] = 0;
        bq.push(goals[i]);
        while(!bq.empty()){
            auto [x, y] = bq.front();
            bq.pop();
            for(auto [dx, dy] : dirs){
                int nx = x + dx, ny = y + dy;
                if(nx >= 0 && nx < r && ny >= 0 && ny < c && grid[nx][ny] != '#' && dist_s[i][nx][ny] == -1){
                    dist_s[i][nx][ny] = dist_s[i][x][y] + 1;
                    bq.push({nx, ny});
                }
            }
        }
    }

    using State = vector<pair<int, int>>;
    using Node = tuple<int, int, State>;
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    map<State, int> best_g;

    int h0 = 0;
    for(int i = 0; i < k; i++){
        h0 = max(h0, dist_s[i][robots[i].first][robots[i].second]);
    }
    best_g[robots] = 0;
    pq.push({h0, 0, robots});

    while(!pq.empty()){
        auto [f, g, state] = pq.top();
        pq.pop();

        if(g > best_g[state]) continue;
        if(state == goals) return g;

        for(auto [dx, dy] : dirs){
            State nxt = state;
            int h = 0;
            for(int i = 0; i < k; i++){
                int nx = state[i].first + dx;
                int ny = state[i].second + dy;
                if(nx >= 0 && nx < r && ny >= 0 && ny < c && grid[nx][ny] != '#'){
                    nxt[i] = {nx, ny};
                }
                h = max(h, dist_s[i][nxt[i].first][nxt[i].second]);
            }
            int ng = g + 1;
            auto it = best_g.find(nxt);
            if(it == best_g.end() || ng < it->second){
                best_g[nxt] = ng;
                pq.push({ng + h, ng, nxt});
            }
        }
    }
    return -1;
}

int main(){
    ifstream fin("input");
    if(!fin){
        cerr << "Failed to open input\n";
        return 1;
    }

    vector<vector<string>> grids;
    vector<string> cur;
    string line;
    while(getline(fin, line)){
        if(!line.empty() && line.back() == '\r'){
            line.pop_back();
        }
        if(line.empty()){
            if(!cur.empty()){
                grids.push_back(cur);
                cur.clear();
            }
        }
        else{
            cur.push_back(line);
        }
    }
    if(!cur.empty()){
        grids.push_back(cur);
    }

    long long ans = 1;
    for(int idx = 0; idx < (int)grids.size(); idx++){
        int steps = solve_map(grids[idx]);
        ans *= steps;
    }
    cout << ans << "\n";
    return 0;
}
