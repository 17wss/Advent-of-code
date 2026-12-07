#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ifstream fin("input");
    if (!fin) {
        cerr << "Failed to open input\n";
        return 1;
    }

    vector<string> grid;
    string line;
    while (getline(fin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (!line.empty()) {
            grid.push_back(line);
        }
    }

    int rows = grid.size();
    int cols = rows > 0 ? grid[0].size() : 0;
    int cnt = 0;
    for(int i=0; i<grid.size(); i++){
        for(int j=0; j<grid.size(); j++){
            char pt = grid[i][j];

            if(pt == '#'){
                int lim = min(grid.size() - i , grid.size() - j);
                for(int h=1; h<lim; h++){
                    if(grid[i][j + h] == '#' 
                        && grid[i + h][j] == '#'
                        && grid[i + h][j + h] == '#'
                    )
                    cnt++;
                }
            }
        }
    }
    cout << cnt << "\n";
    // Access elements as grid[r][c]
    return 0;
}
