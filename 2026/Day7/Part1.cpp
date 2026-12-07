#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <sstream>
#include <map>
#include <utility>

using namespace std;

map<string, vector<string>> adj;
map<string, pair<int, int>> vals;
pair<int, int> parse_pair(const string& s) {
    size_t comma = s.find(',');
    int x = stoi(s.substr(0, comma));
    int y = stoi(s.substr(comma + 1));
    return {x, y};
}

pair<int, int> operator+(const pair<int, int>& a, const pair<int, int>& b) {
    return {a.first + b.first, a.second + b.second};
}

pair<int, int> operator/(const pair<int, int>& a, int k) {
    return {a.first / k, a.second / k};
}

pair<int, int> solve(string s){
    cout << s << "\n";
    if(adj[s].size() == 1){
        return vals[adj[s][0]];
    }
    else if(isdigit(adj[s][1][0])){
        return solve(adj[s][0]) + vals[adj[s][1]];
    }
    else{
        return (solve(adj[s][0]) + solve(adj[s][1])) / 2;
    }
}
int main() {
    ifstream fin("input");
    if (!fin) {
        cerr << "Failed to open input\n";
        return 1;
    }

    string line;
    int seq = 0;
    while (getline(fin, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string name, is_word, third;
        ss >> name >> is_word >> third;

        if (third == "at") {
            string coord_str;
            ss >> coord_str;
            string key = to_string(++seq);
            vals[key] = parse_pair(coord_str);
            adj[name].push_back(key);
        } else if (third == "between") {
            string x, and_word, y;
            ss >> x >> and_word >> y;
            adj[name].push_back(x);
            adj[name].push_back(y);
        } else {
            // Y is dx,dy from X
            string from_word, x;
            ss >> from_word >> x;
            string key = to_string(++seq);
            vals[key] = parse_pair(third);
            adj[name].push_back(x);
            adj[name].push_back(key);
        }
    }
    auto ans = solve("X");
    cout << ans.first << " " << ans.second << "\n";
    return 0;
}
