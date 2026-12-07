#include <fstream>
#include <iostream>
#include <string>
#include<vector>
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
    vector<int>v(7, 0);
    for(auto c: data){
        v[m[c]]++;
    }
    int ans = 0;
    int curr = 1;
    for(int i=0; i<data.size(); i++){
        int j=curr;
        while(true){
            if(v[j]){
                v[j]--;
                break;
            }
            j--;
            if(j == 0)j += 6;
                // cout << j <<"\n";
        }
        ans += curr < j ?j - curr : 6 - curr + j;
        for (auto k : m) {
            if (k.second == j) {
                    // found key: k
                cout << k.first << " ";
                break;
            }
        }
        curr = j;
    }
    cout << ans << "\n";
    return 0;
}