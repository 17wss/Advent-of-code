#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Rule {
    int type;
    int a, b, c;
    double dx, dy;
};

map<string, int> id;

int get_id(string name) {
    auto it = id.find(name);
    if (it != id.end()) return it->second;
    int idx = (int)id.size();
    id[name] = idx;
    return idx;
}

pair<double, double> parse_pair(string s) {
    size_t comma = s.find(',');
    double x = stod(s.substr(0, comma));
    double y = stod(s.substr(comma + 1));
    return {x, y};
}

int main() {
    ifstream fin("input");
    if (!fin) {
        cerr << "Failed to open input\n";
        return 1;
    }

    vector<Rule> rules;
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string name, is_word, third;
        ss >> name >> is_word >> third;

        if (third == "at") {
            string coord_str;
            ss >> coord_str;
            auto [x, y] = parse_pair(coord_str);
            rules.push_back({0, get_id(name), -1, -1, x, y});
        } else if (third == "between") {
            string x, and_word, y;
            ss >> x >> and_word >> y;
            rules.push_back({2, get_id(name), get_id(x), get_id(y), 0, 0});
        } else {
            string from_word, x;
            ss >> from_word >> x;
            auto [dx, dy] = parse_pair(third);
            rules.push_back({1, get_id(name), get_id(x), -1, dx, dy});
        }
    }

    int R = (int)rules.size();
    int C = (int)id.size();

    vector<vector<double>> mat(R, vector<double>(C + 2, 0.0));
    for (int i = 0; i < R; i++) {
        const auto& r = rules[i];
        if (r.type == 0) {
            mat[i][r.a] = 1.0;
            mat[i][C] = r.dx;
            mat[i][C + 1] = r.dy;
        } else if (r.type == 1) {
            mat[i][r.a] = 1.0;
            mat[i][r.b] = -1.0;
            mat[i][C] = r.dx;
            mat[i][C + 1] = r.dy;
        } else {
            mat[i][r.a] = 2.0;
            mat[i][r.b] -= 1.0;
            mat[i][r.c] -= 1.0;
        }
    }

    const double EPS = 1e-9;
    vector<int> pivot_row(C, -1);
    int row = 0;

    for (int col = 0; col < C && row < R; col++) {
        int best = row;
        for (int i = row + 1; i < R; i++) {
            if (fabs(mat[i][col]) > fabs(mat[best][col])) {
                best = i;
            }
        }
        if (fabs(mat[best][col]) < EPS) continue;

        swap(mat[row], mat[best]);
        double div = mat[row][col];
        for (int j = col; j < C + 2; j++) {
            mat[row][j] /= div;
        }

        for (int i = 0; i < R; i++) {
            if (i == row) continue;
            double factor = mat[i][col];
            if (fabs(factor) < EPS) continue;
            for (int j = col; j < C + 2; j++) {
                mat[i][j] -= factor * mat[row][j];
            }
        }

        pivot_row[col] = row;
        row++;
    }

    int r = pivot_row[id["X"]];
    int x = (int)round(mat[r][C]);
    int y = (int)round(mat[r][C + 1]);
    cout << x << "," << y << "\n";
    return 0;
}
