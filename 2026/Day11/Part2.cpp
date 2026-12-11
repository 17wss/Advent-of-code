#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

vector<long long> apply(long long l, long long r, long long cnt, string op, long long val){
    if(op == "+") return {l + val, r + val, cnt};
    else return {val - r, val - l, cnt};
}

int main() {
    ifstream fin("input");
    if (!fin) {
        cerr << "Failed to open input\n";
        return 1;
    }

    long long INF = 100000000000000000LL;
    vector<vector<long long>> segs = {{-INF, INF, 1}};

    string line;
    while (getline(fin, line)) {
        istringstream iss(line);
        string acc, eq, lhs, rhs, cmp, op, bound;
        if (!(iss >> acc >> eq >> lhs >> op >> rhs)) continue;

        long long val = 0;
        if(op == "+"){
            val = stoll(rhs);
        }
        else if(op == "-"){
            val = stoll(lhs);
        }

        string kw, var;
        bool has_cond = false;
        long long bound_i = 0;
        if (iss >> kw >> var >> cmp >> bound) {
            has_cond = true;
            bound_i = stoll(bound);
        }

        if(!has_cond){
            for(int i = 0; i < (int)segs.size(); i++){
                segs[i] = apply(segs[i][0], segs[i][1], segs[i][2], op, val);
            }
            continue;
        }

        vector<vector<long long>> pieces;
        for(auto s : segs){
            long long l = s[0], r = s[1], cnt = s[2];
            if(cmp == "<"){
                long long tl = l, tr = min(r, bound_i - 1);
                if(tl <= tr) pieces.push_back(apply(tl, tr, cnt, op, val));

                long long fl = max(l, bound_i), fr = r;
                if(fl <= fr) pieces.push_back({fl, fr, cnt});
            }
            else if(cmp == ">"){
                long long tl = max(l, bound_i + 1), tr = r;
                if(tl <= tr) pieces.push_back(apply(tl, tr, cnt, op, val));

                long long fl = l, fr = min(r, bound_i);
                if(fl <= fr) pieces.push_back({fl, fr, cnt});
            }
        }

        map<long long, long long> events;
        for(auto p : pieces){
            events[p[0]] += p[2];
            events[p[1] + 1] -= p[2];
        }

        vector<pair<long long, long long>> pts;
        for(auto e : events){
            pts.push_back(e);
        }

        segs.clear();
        long long running = 0;
        for(int i = 0; i + 1 < pts.size(); i++){
            running += pts[i].second;
            if(running > 0){
                long long l = pts[i].first;
                long long r = pts[i + 1].first - 1;
                if(!segs.empty() && segs.back()[2] == running && segs.back()[1] + 1 == l){
                    segs.back()[1] = r;
                }
                else{
                    segs.push_back({l, r, running});
                }
            }
        }
    }

    long long ans = 0;
    for(auto s : segs){
        if(s[0] <= 2026 && 2026 <= s[1]){
            ans = s[2];
            break;
        }
    }

    cout << ans << "\n";
    return 0;
}
