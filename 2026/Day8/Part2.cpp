#include<iostream>
#include<fstream>
#include<string>
#include<algorithm>
using namespace std;

long long seed_sz;
string label, seed;

string solve(long long l , long long r){
    if(r <= seed_sz){
        return seed.substr(l - 1, r - l + 1);
    }

    else if(l <= seed_sz && r > seed_sz){
        return solve(l , seed_sz) + solve(seed_sz + 1, r);
    }

    else{
        long long x = l - seed_sz;
        long long lo = 1, hi = 2000000000LL;
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            if (mid * (mid + 1) / 2 >= x) hi = mid;
            else lo = mid + 1;
        }
        long long n = lo;
        long long S_prev = seed_sz + n * (n - 1) / 2;
        long long S_n = seed_sz + n * (n + 1) / 2;

        if(r > S_n){
            return solve(l, S_n) + solve(S_n + 1, r);
        }

        long long c = S_prev + 2 * n;
        string res = solve(c - r, c - l);
        reverse(res.begin(), res.end());
        return res;
    }

}
int main(){
    ifstream fin("input");
    long long start, length;
    fin >> label >> seed;
    fin >> label >> label >> start;
    fin >> label >> label >> length;
    start += 100000000000000;
    seed_sz = seed.size();
    cout << solve(start, start + length - 1) << "\n";
}
