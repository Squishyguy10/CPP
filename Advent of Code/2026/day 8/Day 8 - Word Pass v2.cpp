#include "include.h"

using namespace std;

int main() {
    ifstream file("inputs/Word Pass.txt");
    if(!file) {
        cerr << "inputs/Word Pass.txt not found\n";
        return 1;
    }

    string seed;
    size_t pswrdStart;
    size_t pswrdLen;

    string dummy;
    file >> dummy >> seed;
    file >> dummy >> dummy >> pswrdStart;
    file >> dummy >> dummy >> pswrdLen;

    const size_t OFFSET = 0;
    pswrdStart += OFFSET;
    seed.reserve(pswrdStart + pswrdLen);
    
    size_t count = seed.size();
    for(int i = 1; count < pswrdStart + pswrdLen; i++) {
        string subs = seed.substr(0, i);
        reverse(subs.begin(), subs.end());
        seed += subs;
        count += i;
    }

    cout << seed.substr(pswrdStart-1, pswrdLen) << endl;
}
