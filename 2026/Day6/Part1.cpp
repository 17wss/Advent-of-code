#include <fstream>
#include <iostream>
#include <string>
#include<vector>
#include<numeric>
#include<sstream>
#include<queue>

using namespace std;
const int MAX = 1e5;
vector<int>indegree(MAX , 0);

int main() {
    ifstream fin("input");
    if (!fin) {
        cerr << "Failed to open input\n";
        return 1;
    }

    string s;
    vector<vector<int>>adj(MAX);
    while (fin >> s) {
        size_t idx = s.find('-');
        int a = stoi(s.substr(0 ,idx));
        s = s.substr(idx+1);
        stringstream ss(s);
        string token;
        while (getline(ss, token, ',')) {
            int t = stoi(token);
            indegree[a]++;
            indegree[t]++;
            adj[a].push_back(t);
            adj[t].push_back(a);
        }
    }
    queue<int>st;
    vector<int>visited(MAX, 0);
    for(int i=0; i<MAX; i++){
        if(indegree[i] == 3){
            st.push(i);
            // cout << i << "\n";
        }
    }
    while(st.size() != 1){
        int c = st.front();
        st.pop();
        for(auto p: adj[c]){

            if(visited[p]) continue;
            if(indegree[p] == 4){
                visited[p] = 1;
                st.push(p);
            }
        }
        
    }
    cout << st.front() << "\n";
    return 0;
}
