#include "include.h"

using namespace std;

int main() {
    ifstream file("inputs/Dusty Shed.txt");
    if (!file) {
        cerr << "Could not open input file: /inputs/Dusty Shed.txt" << endl;
        return 1;
    }

    vector<int> nums;
    int n;
    while(file >> n) {
        nums.push_back(n);
    }
    
    unordered_map<int, int> freq;
    for(int id : nums) {
        freq[id]++;
    }

    int common_id_1 = 0, max_count_1 = INT_MAX;
    int common_id_2 = 0, max_count_2 = INT_MAX;
    int common_id_3 = 0, max_count_3 = INT_MAX;
    for(const auto& [id, count] : freq) {
        if(count < max_count_1) {
            common_id_3 = common_id_2;
            max_count_3 = max_count_2;

            common_id_2 = common_id_1;
            max_count_2 = max_count_1;

            common_id_1 = id;
            max_count_1 = count;
        }
        else if(count < max_count_2) {
            common_id_3 = common_id_2;
            max_count_3 = max_count_2;

            common_id_2 = id;
            max_count_2 = count;
        }
        else if(count < max_count_3) {
            common_id_3 = id;
            max_count_3 = count;
        }
    }
    cout << common_id_1 * common_id_2 * common_id_3 << endl;
}
