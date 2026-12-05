#include "include.h"

using namespace std;

int main() {
    ifstream file("inputs/Foggy Forest.txt");
    if(!file) {
        cerr << "inputs/Foggy Forest.txt not found\n";
        return 1;
    }

    vector<string> grid;
    string line;
    while(file >> line) {
        grid.push_back(line);
    }

    const size_t m = grid.size();
    const size_t n = grid[0].size();
    int count = 0;

    for(int row = 0; row < m; row++) {
        for(int i = 0; i < n; i++) {
            for(int j = i+1; j < n; j++) {
                if(grid[row][i] == '#' && grid[row][j] == '#') {
                    int dist = j - i;
                    if(row + dist < m && grid[row + dist][i] == '#' && grid[row + dist][j] == '#')
                        count++;
                }
            }
        }
    }
    cout << m << " " << n << " ";
    cout << count << endl;
}
