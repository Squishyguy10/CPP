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

    unordered_set<int> seen;
    queue<int> q;
    q.push(0);
    while(!q.empty()) {
        int currNum = q.front();
        q.pop();

        if(seen.contains(currNum) || currNum > 9999)
            continue;

        seen.insert(currNum);

        if(hasBksp) {
            q.push(currNum / 10);
        }
        if(hasOct) {
            int oct = 0;
            int place = 1;
            for(int i = currNum; i > 0; i /= 8) {
                oct += (i % 8) * place;
                place *= 10;
            }
            q.push(oct);
        }
        for(int i : nums) {
            q.push(currNum * 10 + i);
        }
        for(int i : mult) {
            q.push(currNum * i);
        }
        for(int i : div) {
            q.push(currNum / i);
        }
        for(const auto& [from, to] : replace) {
            if(currNum == 0 && from == 0) {
                q.push(to);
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
            q.push(replaced);
        }
    }
    
    int sum = 0;
    for(int i : seen) {
        sum += i;
    }
    cout << "sum: " << sum << endl;
}
