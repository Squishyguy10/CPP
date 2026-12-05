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

    // check for top left, then find top right
    for(int row = 0; row < m; row++) {
        for(int i = 0; i < n; i++) {
            for(int rightRow = 0; rightRow <= row; rightRow++) {
                for(int j = i+1; j < n; j++) {
                    if(grid[row][i] == '#' && grid[rightRow][j] == '#') {
                        int xDist = j - i;
                        int yDist = rightRow - row;
                        if(0 <= row + xDist && row + xDist < m
                        && 0 <= i - yDist && i - yDist < n
                        && 0 <= rightRow + xDist && rightRow + xDist < m
                        && 0 <= j - yDist && j - yDist < n)
                            if(grid[row + xDist][i - yDist] == '#' && grid[rightRow + xDist][j - yDist] == '#')
                                count++;
                    }
                }
            }
        }
    }

    cout << count << endl;
}
