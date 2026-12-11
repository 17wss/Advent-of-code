#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;


long long s(string i, long long curr){
    if(i == "acc") return curr;
    else return stoll(i);
}
int main() {
    ifstream fin("input");
    if (!fin) {
        cerr << "Failed to open input\n";
        return 1;
    }

    string line;
    long long curr = 2026;

    while (getline(fin, line)) {
        istringstream iss(line);
        string acc, eq, lhs, op_str, rhs, cmp , op,bound;
        long long lhs_i , rhs_i ,bound_i;
        if (!(iss >> acc >> eq >> lhs >> op >> rhs)) continue;

        lhs_i = s(lhs, curr);
        rhs_i = s(rhs, curr);

        string kw, var;
        if (iss >> kw >> var >> cmp >> bound) {
            bound_i = s(bound, curr);
            if (cmp == "<" && !(curr < bound_i)) continue;
            if (cmp == ">" && !(curr > bound_i)) continue;
        }

        if(op == "+"){

            curr = lhs_i + rhs_i;
        }

        else if(op == "-"){
            curr = lhs_i - rhs_i;
        }

        cout << curr << "\n";
    }

    cout << curr << "\n";

    return 0;
}
