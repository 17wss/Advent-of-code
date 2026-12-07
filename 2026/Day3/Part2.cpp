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
    long long cnt = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int lim = min(rows - i, cols - j);
            for (int h = 1; h < lim; h++) {
                if (grid[i][j] == '#' &&
                    grid[i][j + h] == '#' &&
                    grid[i + h][j] == '#' &&
                    grid[i + h][j + h] == '#') {
                    cnt++;
                }

                for (int k = 1; k < h; k++) {
                    if (grid[i][j + k] == '#' &&
                        grid[i + k][j + h] == '#' &&
                        grid[i + h][j + h - k] == '#' &&
                        grid[i + h - k][j] == '#') {
                        cnt++;
                    }
                }
            }
        }
    }

    cout << cnt << "\n";
    return 0;
}
