#include<iostream>
#include<fstream>
#include<string>
#include<algorithm>
using namespace std;

int main(){
    ifstream fin("input");
    string label, seed;
    int start, length;
    fin >> label >> seed;
    fin >> label >> label >> start;
    fin >> label >> label >> length;

    string s2 = seed;
    int i = 1, idx = 0;
    while(seed.size() <= 10000){
        string s = seed.substr(idx, i);
        // cout << s << "\n";
        reverse(s.begin() , s.end());
        s2 += s;
        idx ++;
        i++;
        seed = s2;
    }
    cout << seed.substr(start - 1, length);
}
