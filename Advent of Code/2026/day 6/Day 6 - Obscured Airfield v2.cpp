#include "include.h"

using namespace std;

vector<pair<int, int>> translate(pair<int, int> coord) {
    return {
        {coord.first, coord.second},
        {-coord.first, coord.second},
        {coord.first, -coord.second},
        {-coord.first, -coord.second},
        {coord.second, coord.first},
        {-coord.second, coord.first},
        {coord.second, -coord.first},
        {-coord.second, -coord.first}
    };
}

pair<int, int> getDistance(pair<int, int> coord1, pair<int, int> coord2) {
    return {coord1.first - coord2.first, coord1.second - coord2.second};
}


int main() {
    ifstream file("inputs/Obscured Airfield.txt");
    if(!file) {
        cerr << "inputs/Obscured Airfield.txt not found\n";
        return 1;
    }

    unordered_map<int, vector<int>> graph;
    unordered_map<int, int> degrees;
    unordered_map<int, pair<int, int>> coordinates;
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

    vector<int> xAxis;
    int sideSum = 0;
    for(const auto& [key, value] : degrees) {
        if(value == 3) {
            sideSum++;
        }
        else if(xAxis.empty() && value == 2) {
            xAxis.push_back(key);
        }
    }
    int sideLength = (sideSum + 8) / 4;
    
    for(int x = 0; x < sideLength; x++) {
        coordinates[xAxis[x]] = {x, 0};
        for(int node : graph[xAxis[x]]) {
            if(!coordinates.contains(node) && degrees[node] <= 3) {
                xAxis.push_back(node);
                break;
            }
        }
    }

    for(int y = 1; y < sideLength; y++) {
        vector<int> temp(sideLength);
        for(int i = 0; i < sideLength; i++) {
            for(int node : graph[xAxis[i]]) {
                if(!coordinates.contains(node)) {
                    coordinates[node] = {i, y};
                    temp[i] = node;
                    break;
                }
            }
        }
        xAxis = move(temp);
    }

    const pair<int, int> id1 = {47, 30};
    const pair<int, int> id2 = {29, 59};
    const pair<int, int> id3 = {56, 35}; 
    const pair<int, int> dist_1_2 = getDistance(id1, id2);
    const pair<int, int> dist_1_3 = getDistance(id1, id3);
    const pair<int, int> dist_2_3 = getDistance(id2, id3);

    vector<pair<int, int>> translations1 = translate(coordinates[1]);
    vector<pair<int, int>> translations2 = translate(coordinates[2]);
    vector<pair<int, int>> translations3 = translate(coordinates[3]);
    for(int i = 0; i < 8; i++) {
        const pair<int, int> dist_t1_t2 = getDistance(translations1[i], translations2[i]);
        const pair<int, int> dist_t1_t3 = getDistance(translations1[i], translations3[i]);
        const pair<int, int> dist_t2_t3 = getDistance(translations2[i], translations3[i]);
        if(dist_1_2 == dist_t1_t2 && dist_1_3 == dist_t1_t3 && dist_2_3 == dist_t2_t3) {
            const pair<int, int> diff = getDistance(id1, translations1[i]);
            vector<pair<int, int>> translations2026 = translate(coordinates[2026]);
            const pair<int, int> id2026 = {
                translations2026[i].first + diff.first,
                translations2026[i].second + diff.second
            };

            cout << "2026: " << id2026.first << ", " << id2026.second << endl;
            return 0;
        }
    }
}
