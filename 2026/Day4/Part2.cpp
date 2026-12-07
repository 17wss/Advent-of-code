#include <fstream>
#include <iostream>
#include <string>

using namespace std;

int min_period(const string& s) {
    int n = static_cast<int>(s.size());
    for (int l = 1; l <= n; l++) {
        bool ok = true;
        for (int r = 0; r < l && ok; r++) {
            char color = '?';
            for (int i = r; i < n; i += l) {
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
    return n;
}

int main() {
    ifstream fin("input");
    if (!fin) {
        cerr << "Failed to open input\n";
        return 1;
    }

    string all;
    string s;
    while (fin >> s) {
        all += s;
    }

    cout << min_period(all) << "\n";
    return 0;
}
