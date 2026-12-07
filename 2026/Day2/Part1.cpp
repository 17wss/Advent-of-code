#include <fstream>
#include <iostream>
#include <string>
#include<map>
using namespace std;

int main() {
    ifstream fin("input");
    if (!fin) {
        cerr << "Failed to open input\n";
        return 1;
    }
    map<char, int> m = {
    {'r', 1}, {'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6}
    };
    string data;
    getline(fin, data);

    // Strip trailing '\r' if present (CRLF safety)
    if (!data.empty() && data.back() == '\r') {
        data.pop_back();
    }
    int curr = 1 , ans = 0;
    for(auto c: data){
        ans += curr < m[c] ? m[c] - curr : 6 - curr + m[c];
        curr = m[c];
    }

    cout << ans << "\n";
    return 0;
}
