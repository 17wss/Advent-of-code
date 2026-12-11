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

int main() {
    ifstream fin("input");
    if (!fin) {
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
    for(auto g : grids){
        grid = g;

        int r = grid.size();
        int c = r > 0 ? grid[0].size() : 0;

        vector<pair<int, int>>robot;
        for (int i = 0; i < r; i++) {
            for (int j = 0; j < c; j++) {
                if (grid[i][j] == '@') robot.push_back({i, j});
            }
        }

        int steps = 0;
        
        for(auto pos : robot){

            queue<pair<pair<int, int>, int>> q;
            vector<vector<bool>>visited(r, vector(c, false));
            q.push({pos, 0});

            while(!q.empty()){
                auto p = q.front();
                int x = p.first.first;
                int y = p.first.second;
                int dis = p.second;
                q.pop();

                if(grid[x][y] == 'S'){
                    steps += dis;
                    break;
                }

                for(auto d : dirs){
                    int nx = x + d.first;
                    int ny = y + d.second;
                    if(nx >= 0 && nx < r && ny >= 0 && ny < c){
                        if(grid[nx][ny] == '#' || visited[nx][ny]) continue;
                        q.push({{nx, ny}, dis + 1});
                        visited[nx][ny] = true;
                    }
                }
            }
        }
        ans *= steps;
        
    }
    cout << ans << "\n";
    return 0;
}
