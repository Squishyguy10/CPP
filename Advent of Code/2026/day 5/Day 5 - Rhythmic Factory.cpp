#include "include.h"

using namespace std;


int main() {
    ifstream file("inputs/Rhythmic Factory.txt");
    if(!file) {
        cerr << "inputs/Rhythmic Factory.txt not found\n";
        return 1;
    }

    bool hasBksp = false;
    bool hasOct = false;
    vector<int> div;
    vector<int> nums;
    vector<int> mult;
    vector<pair<int, int>> replace;

    string line;
    while(file >> line) {
        string parse = line.substr(1, line.size() - 2);
        if(parse[0] == 'b') {
            hasBksp = true;
        }
        else if(parse[0] == 'o') {
            hasOct = true;
        }
        else if(parse[0] == '*') {
            mult.push_back(stoi(parse.substr(1)));
        }
        else if(parse[0] == '/') {
            div.push_back(stoi(parse.substr(1)));
        }
        else if(auto itr = parse.find('-'); itr != parse.npos) {
            replace.push_back({stoi(parse.substr(0, itr)), stoi(parse.substr(itr+2))});
        }
        else {
            nums.push_back(stoi(parse));
        }
    }
    
    function<void()> printAll = [&]() {
        if(hasBksp) {
            cout << "bksp" << endl;
        }
        if(hasOct) {
            cout << "oct" << endl;
        }
        cout << "mult: ";
        for(const int i : mult) {
            cout << "*" << i << " ";
        }
        cout << "\ndiv: ";
        for(const int i : div) {
            cout << "/" << i << " ";
        }
        cout << "\nnums: ";
        for(const int i : nums) {
            cout << i << " ";
        }
        cout << "\nreplace: ";
        for(const auto& [from, to] : replace) {
            cout << from << "->" << to << " ";
        }
        cout << endl;
    };

    unordered_map<int, int> presses;
    function<void(int, int)> backtrack = [&](int currNum, int currPresses) {
        if(presses.contains(currNum) && currPresses >= presses[currNum]) { // no diff
            return;
        }
        if(!presses.contains(currNum)) {
            presses.insert({currNum, currPresses});
        }
        else {
            presses[currNum] = currPresses;
        }
        if(presses[currNum] >= 3) { // over 3 presses
            return;
        }

        if(hasBksp) {
            backtrack(currNum / 10, currPresses + 1);
        }
        if(hasOct) {
            int oct = 0;
            int place = 1;
            for(int i = currNum; i > 0; i /= 8) {
                oct += (i % 8) * place;
                place *= 10;
            }
            backtrack(oct, currPresses + 1);
        }
        for(int i : nums) {
            backtrack(currNum * 10 + i, currPresses + 1);
        }
        for(int i : mult) {
            backtrack(currNum * i, currPresses + 1);
        }
        for(int i : div) {
            backtrack(currNum / i, currPresses + 1);
        }
        for(const auto& [from, to] : replace) {
            if(currNum == 0 && from == 0) {
                backtrack(to, currPresses + 1);
                continue;
            }
            int replaced = 0;
            int place = 1;
            for(int i = currNum; i > 0; i /= 10) {
                int digit = i % 10;
                if(digit == from) {
                    digit = to;
                }
                replaced += digit * place;
                place *= 10;
            }
            backtrack(replaced, currPresses + 1);
        }
    };

    backtrack(0, 0);
    
    int sum = 0;
    for(const auto& [n, freq] : presses) {
        cout << n << ": " << freq << endl;
        sum += n;
    }
    cout << "sum: " << sum << endl;
}
