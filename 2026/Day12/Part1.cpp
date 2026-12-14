#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <queue>
#include <array>
#include <tuple>
using namespace std;

const long long INF = 1e18;

const vector<pair<int, int>> dirs = {
    {-1, 0},
    {1, 0},
    {0, -1},
    {0, 1}
};
const int opp[4] = {1, 0, 3, 2};

using Mat = array<array<long long, 4>, 4>;

map<char, vector<string>> map1;
map<char, vector<string>> map2;
int grid_size;

Mat calc_layer0(char c){
    int mid = grid_size / 2;
    pair<int, int> doors[4] = {
        {0, mid},
        {grid_size - 1, mid},
        {mid, 0},
        {mid, grid_size - 1}
    };

    Mat res;
    for(int i = 0; i < 4; i++) res[i].fill(INF);

    for(int s = 0; s < 4; s++){
        vector<vector<int>> dist(grid_size, vector<int>(grid_size, -1));
        queue<pair<int, int>> q;
        auto [sx, sy] = doors[s];
        dist[sx][sy] = 0;
        q.push({sx, sy});

        while(!q.empty()){
            auto [x, y] = q.front();
            q.pop();
            for(auto [dx, dy] : dirs){
                int nx = x + dx;
                int ny = y + dy;
                if(nx >= 0 && nx < grid_size && ny >= 0 && ny < grid_size){
                    if(map2[c][nx][ny] == '#' || dist[nx][ny] != -1) continue;
                    dist[nx][ny] = dist[x][y] + 1;
                    q.push({nx, ny});
                }
            }
        }

        for(int t = 0; t < 4; t++){
            auto [tx, ty] = doors[t];
            if(dist[tx][ty] != -1) res[s][t] = dist[tx][ty];
        }
    }
    return res;
}

Mat calc_next_layer(char c, const map<char, Mat>& prev_dp){
    int mid = grid_size / 2;
    tuple<int, int, int> outer[4] = {
        {0, mid, 0},
        {grid_size - 1, mid, 1},
        {mid, 0, 2},
        {mid, grid_size - 1, 3}
    };

    Mat res;
    for(int i = 0; i < 4; i++) res[i].fill(INF);

    using State = tuple<long long, int, int, int>;

    for(int s = 0; s < 4; s++){
        vector<vector<array<long long, 4>>> dist(grid_size, vector<array<long long, 4>>(grid_size));
        for(int i = 0; i < grid_size; i++){
            for(int j = 0; j < grid_size; j++){
                dist[i][j].fill(INF);
            }
        }

        priority_queue<State, vector<State>, greater<State>> pq;
        auto [sx, sy, ss] = outer[s];
        dist[sx][sy][ss] = 0;
        pq.push({0, sx, sy, ss});

        while(!pq.empty()){
            auto [d, x, y, side] = pq.top();
            pq.pop();
            if(d > dist[x][y][side]) continue;

            char sub = map1[c][x][y];
            const Mat& sub_mat = prev_dp.at(sub);
            for(int side2 = 0; side2 < 4; side2++){
                if(sub_mat[side][side2] >= INF) continue;
                long long nd = d + sub_mat[side][side2];
                if(nd < dist[x][y][side2]){
                    dist[x][y][side2] = nd;
                    pq.push({nd, x, y, side2});
                }
            }

            int nx = x + dirs[side].first;
            int ny = y + dirs[side].second;
            if(nx >= 0 && nx < grid_size && ny >= 0 && ny < grid_size){
                int nside = opp[side];
                if(d + 1 < dist[nx][ny][nside]){
                    dist[nx][ny][nside] = d + 1;
                    pq.push({d + 1, nx, ny, nside});
                }
            }
        }

        for(int t = 0; t < 4; t++){
            auto [tx, ty, ts] = outer[t];
            res[s][t] = dist[tx][ty][ts];
        }
    }
    return res;
}

int main(){
    ifstream fin("input");
    if(!fin){
        cerr << "Failed to open input\n";
        return 1;
    }

    string line;
    while(getline(fin, line)){
        if(!line.empty() && line.back() == '\r'){
            line.pop_back();
        }
        if(line.rfind("Room \"", 0) == 0){
            char name = line[line.find('"') + 1];

            while(getline(fin, line)){
                if(!line.empty() && line.back() == '\r') line.pop_back();
                if(line.empty()){
                    if(!map1[name].empty()) break;
                }
                else{
                    map1[name].push_back(line);
                }
            }

            while(getline(fin, line)){
                if(!line.empty() && line.back() == '\r') line.pop_back();
                if(line.empty()){
                    if(!map2[name].empty()) break;
                }
                else{
                    map2[name].push_back(line);
                }
            }
        }
    }

    grid_size = map1.begin()->second.size();

    vector<map<char, Mat>> dp(10);
    for(auto& [c, _] : map1){
        dp[0][c] = calc_layer0(c);
    }

    for(int layer = 1; layer <= 9; layer++){
        for(auto& [c, _] : map1){
            dp[layer][c] = calc_next_layer(c, dp[layer - 1]);
        }
        cout << "Layer " << layer << " (T: L -> R) = " << dp[layer]['T'][2][3] << "\n";
    }

    return 0;
}
