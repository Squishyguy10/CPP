#include "include.h"

using namespace std;

int main() {
    ifstream file("inputs/Fulminating Farmland.txt");
    if(!file) {
        cerr << "inputs/Fulminating Farmland.txt not found\n";
        return 1;
    }

    string input;
    file >> input;

    unordered_map<char, int> rMap = {
        {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}, {'r', 6}
    };
    unordered_map<char, int> oMap = {
        {'o', 6}, {'y', 1}, {'g', 2}, {'b', 3}, {'v', 4}, {'r', 5}
    };
    unordered_map<char, int> yMap = {
        {'o', 5}, {'y', 6}, {'g', 1}, {'b', 2}, {'v', 3}, {'r', 4}
    };
    unordered_map<char, int> gMap = {
        {'o', 4}, {'y', 5}, {'g', 6}, {'b', 1}, {'v', 2}, {'r', 3}
    };
    unordered_map<char, int> bMap = {
        {'o', 3}, {'y', 4}, {'g', 5}, {'b', 6}, {'v', 1}, {'r', 2}
    };
    unordered_map<char, int> vMap = {
        {'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6}, {'r', 1}
    };

    int count = 0;
    char curr = 'r';
    for(char c : input) {
        if(curr == 'r')
            count += rMap[c];
        else if(curr == 'o')
            count += oMap[c];
        else if(curr == 'y')
            count += yMap[c];
        else if(curr == 'g')
            count += gMap[c];
        else if(curr == 'b')
            count += bMap[c];
        else if(curr == 'v')
            count += vMap[c];
        curr = c;
    }
    cout << count << endl;
}
