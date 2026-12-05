#include "include.h"

using namespace std;

bool check(const string& s, const string& curr, const int minSize) {
    if(curr.size() < minSize) {
        return false;
    }
    
    int i = 0;
    for(char c : s) {
        if(c == '?' || c == curr[i]) {
            i++;
            i %= curr.size();
        }
        else {
            return false;
        }
    }
    return true;
}


int main() {
    ifstream file("inputs/Perilous Pier.txt");
    if(!file) {
        cerr << "inputs/Perilous Pier.txt not found\n";
        return 1;
    }
    int count = 0;

    string line;
    vector<string> inputs;
    while(file >> line) {
        inputs.push_back(line);
    }

    for(const string& s : inputs) {
        unordered_set<char> seen;

        for(char c : s) {
            if(c != '?')
                seen.insert(c);
        }
        
        // only '?' or only 1 char
        if(seen.size() == 0 || seen.size() == 1) {
            count++;
            continue;
        }

        vector<string> substrings = {""};
        bool done = false;
        
        for(int i = 0; i < s.size(); i++) {
            vector<string> temp;
            for(string& curr : substrings) {
                for(char c : seen) {
                    curr.push_back(c);
                    if(check(s, curr, seen.size())) {
                        count += curr.size();
                        done = true;
                        break;
                    }
                    temp.push_back(curr);
                    curr.pop_back();
                }
                if(done) {
                    break;
                }
            }
            if(done) {
                break;
            }
            substrings = move(temp);
        }
    }

    cout << "sum: " << count << endl;
}
