#include "include.h"

using namespace std;


int main() {
    ifstream file("inputs/Perilous Pier.txt");
    if(!file) {
        cerr << "inputs/Perilous Pier.txt not found\n";
        return 1;
    }

    string input, line;
    while(file >> line) {
        input += line;
    }

    for(int length = 6; length < input.size(); length++) {
        bool works = true;
        for(int i = 0; i < length; i++) {
            unordered_set<char> seen;
            for(int j = 0; (j*length + i) < input.size(); j++) {
                if(input[j*length + i] != '?') {
                    seen.insert(input[j*length + i]);
                    if(seen.size() > 1) {
                        works = false;
                        break;
                    }
                }
            }
            if(seen.size() > 1) {
                break;
            }
        }
        if(works) {
            cout << length << endl;
            return 0;
        }
    }
}
