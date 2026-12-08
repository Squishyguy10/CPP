#include "include.h"

using namespace std;

int main() {
    ifstream file("inputs/Word Pass.txt");
    if(!file) {
        cerr << "inputs/Word Pass.txt not found\n";
        return 1;
    }

    string seed;
    int pswrdStart;
    int pswrdLen;

    string dummy;
    file >> dummy >> seed;
    file >> dummy >> dummy >> pswrdStart;
    file >> dummy >> dummy >> pswrdLen;
    seed.reserve(pswrdStart + pswrdLen);

    for(int i = 0; seed.size() < pswrdStart + pswrdLen; i++) {
        string subs = seed.substr(i, i+1);
        reverse(subs.begin(), subs.end());
        seed += subs;
    }

    cout << seed.substr(pswrdStart-1, pswrdLen) << endl;
}
