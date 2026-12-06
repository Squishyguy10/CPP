#include "include.h"

using namespace std;

int main() {
    ifstream file("inputs/Obscured Airfield.txt");
    if(!file) {
        cerr << "inputs/Obscured Airfield.txt not found\n";
        return 1;
    }

    unordered_map<int, vector<int>> graph;
    unordered_map<int, int> degrees;
    unordered_map<int, int> distanceToEdge;

    string line;
    while(file >> line) {
        auto itr = line.find('-');
        int first = stoi(line.substr(0, itr));
        istringstream iss(line.substr(itr+1));
        string next;
        while(getline(iss, next, ',')) {
            int second = stoi(next);
            graph[first].push_back(second);
            graph[second].push_back(first);
            degrees[first]++;
            degrees[second]++;
        }
    }

    queue<int> q;
    for(const auto& [key, value] : degrees) {
        if(value < 4) {
            distanceToEdge[key] = 0;
            q.push(key);
        }
    }

    int distance = 1;
    while(!q.empty()) {
        int len = q.size();
        while(len--) {
            int curr = q.front();
            q.pop();
            for(int n : graph[curr]) {
                if(!distanceToEdge.contains(n)) {
                    distanceToEdge[n] = distanceToEdge[curr] + 1;
                    q.push(n);
                }
            }
        }
        distance++;
    }

    int mid = 0;
    int midDistance = 0;
    for(const auto& [key, value] : distanceToEdge) {
        if(value > midDistance) {
            midDistance = value;
            mid = key;
        }
    }

    cout << "middle: " << mid << endl;
    cout << "radius: " << midDistance << endl;
}
