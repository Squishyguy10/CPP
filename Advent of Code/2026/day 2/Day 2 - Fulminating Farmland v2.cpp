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

    unordered_map<char, int> freq;
    for(char c : input) {
        freq[c]++;
    }

    int count = 0;
    char prev = 'r';
    
    count += 6*freq['r'];

    if(freq.contains('v')) {
        count--;
        count += 6*freq['v'];
        prev = 'v';
    }
    if(freq.contains('b')) {
        if(prev == 'r')
            count-= 2;
        else if(prev == 'v')
            count--;
        count += 6*freq['b'];
        prev = 'b';
    }
    if(freq.contains('g')) {
        if(prev == 'r')
            count-= 3;
        else if(prev == 'v')
            count-= 2;
        else if(prev == 'b')
            count--;
        count += 6*freq['g'];
        prev = 'g';
    }
    if(freq.contains('y')) {
        if(prev == 'r')
            count-= 4;
        else if(prev == 'v')
            count-= 3;
        else if(prev == 'b')
            count-= 2;
        else if(prev == 'g')
            count--;
        count += 6*freq['y'];
        prev = 'y';
    }
    if(freq.contains('o')) {
        if(prev == 'r')
            count-= 5;
        else if(prev == 'v')
            count-= 4;
        else if(prev == 'b')
            count-= 3;
        else if(prev == 'g')
            count-= 2;
        else if(prev == 'y')
            count--;
        count += 6*freq['o'];
    }
    cout << count << endl;
}
