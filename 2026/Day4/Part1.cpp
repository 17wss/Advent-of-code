#include <fstream>
#include <iostream>
#include <string>

using namespace std;

int min_period(string s){
    for (int l = 1; l <=s.size(); l++) {
        bool ok = true;
        for (int r = 0; r < l && ok; r++) {
            char color = '?';
            for (int i = r; i < s.size(); i += l) {
                if (s[i] == '?') continue;
                if (color == '?') {
                    color = s[i];
                } else if (s[i] != color) {
                    ok = false;
                    break;
                }
            }
        }
        if (ok) return l;
    }
    return s.size();
}

int main() {
    ifstream fin("input");
    if (!fin) {
        cerr << "Failed to open input\n";
        return 1;
    }

    long long total = 0;
    string s;
    while (fin >> s) {
        total += min_period(s);
    }

    cout << total << "\n";
    return 0;
}
