#include "include.h"

using namespace std;

struct coord {
    int x;
    int y;
};

struct awayFrom {
    coord crd;
    string dest;
};

struct between {
    string point1;
    string point2;
};

const coord addCoords(const coord& c1, const coord& c2) {
    const coord& output = {c1.x + c2.x, c1.y + c2.y};
    return output;
}

const coord getMid(const coord& c1, const coord& c2) {
    const coord& output = {(c1.x + c2.x) / 2, (c1.y + c2.y) / 2};
    return output;
}

const coord getNegative(const coord& c) {
    const coord& output = {-c.x, -c.y};
    return output;
}

const coord getInputCoord(const string& s) {
    const auto itr = s.find(',');
    const coord& crd = {stoi(s.substr(0, itr)), stoi(s.substr(itr + 1))};
    return crd;
}

int main() {
    ifstream file("inputs/Lava Flows.txt");
    if(!file) {
        cerr << "inputs/Lava Flows.txt not found\n";
        return 1;
    }

    unordered_map<string, coord> coordinates;
    unordered_map<string, awayFrom> froms;
    unordered_map<string, between> betweens;
    string line;
    while(getline(file, line)) {
        istringstream iss(line);
        vector<string> words;
        string curr;
        while(getline(iss, curr, ' ')) {
            words.push_back(curr);
        }

        if(words[2] == "at") {
            coordinates.insert({words[0], getInputCoord(words[3])});
        }
        else if(words[2] == "between") {
            betweens.insert({words[0], {words[3], words[5]}});
        }
        else {
            froms.insert({words[0], {getInputCoord(words[2]), words[4]}});
            // froms.insert({words[4], {getNegative(getInputCoord(words[2])), words[0]}});
        }
    }
    
    stack<string> q;
    q.push("NGSRPC");

    while(!q.empty()) {
        const string& curr = q.top();

        if(coordinates.contains(curr)) {
            q.pop();
        }
        else if(froms.contains(curr)) {
            const awayFrom& temp = froms[curr];
            if(coordinates.contains(temp.dest)) {
                coordinates.insert({curr, addCoords(temp.crd, coordinates[temp.dest])});
                q.pop();
            }
            else {
                q.push(temp.dest);
            }
        }
        else if(betweens.contains(curr)) {
            const between& temp = betweens[curr];
            if(coordinates.contains(temp.point1) && coordinates.contains(temp.point2)) {
                coordinates.insert({curr, getMid(coordinates[temp.point1], coordinates[temp.point2])});
                q.pop();
            }
            else {
                q.push(temp.point1);
                q.push(temp.point2);
            }
        }
        else {
            
        }
    }

    if(coordinates.contains("NGSRPC"))
        cout << "NGSRPC: " << coordinates["NGSRPC"].x << " " << coordinates["NGSRPC"].y << endl;
    else
        cout << "wtf v2" << endl;
}
