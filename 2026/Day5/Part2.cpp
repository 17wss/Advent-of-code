#include <array>
#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>

using namespace std;

using ButtonFn = long long (*)(long long);

template <long long A>
long long btn_append(long long x) {
    if (x == 0) return A;
    return stoll(to_string(x) + to_string(A));
}

template <long long A>
long long btn_mul(long long x) {
    return x * A;
}

template <long long A>
long long btn_div(long long x) {
    return x / A;
}

template <long long A, long long B>
long long btn_replace(long long x) {
    string s = to_string(x);
    string from = to_string(A);
    string to = to_string(B);
    string res;
    size_t pos = 0;
    while (true) {
        size_t found = s.find(from, pos);
        if (found == string::npos) {
            res.append(s, pos, string::npos);
            break;
        }
        res.append(s, pos, found - pos);
        res.append(to);
        pos = found + from.size();
    }
    return stoll(res);
}

long long btn_oct(long long x) {
    long long res = 0;
    long long place = 1;
    while (x > 0) {
        res += (x % 8) * place;
        x /= 8;
        place *= 10;
    }
    return res;
}

long long btn_bksp(long long x) {
    return x / 10;
}

// Hardcoded buttons from input:
// [oct] [*7] [4] [0->3] [9] [*6] [1->9] [/3] [bksp]
constexpr array<ButtonFn, 9> BUTTONS = {
    btn_oct,
    btn_mul<7>,
    btn_append<4>,
    btn_replace<0, 3>,
    btn_append<9>,
    btn_mul<6>,
    btn_replace<1, 9>,
    btn_div<3>,
    btn_bksp,
};

int n = 10000;
unordered_set<int>s;
vector<int>visited(n + 1, 0);
long long ans = 0;

void solve(int curr){
    // cout << curr << "\n";
    s.insert(curr);


    for (ButtonFn fn : BUTTONS) {
        
        int next = fn(curr);
        if(next >= n) continue;
        if(visited[next]) continue;
        visited[next] = 1;
        solve(next);
    }
}
int main() {
    solve(0);
    for(auto c: s){
        ans += c;
    }
    cout << ans << "\n";
    return 0;
}
