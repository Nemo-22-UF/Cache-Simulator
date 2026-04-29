#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<string> trace = {
        "0x00000000", "0x00000004", "0x00000010", "0x00000020",
        "0x00000000", "0x00000010", "0x00000024", "0x00000030",
        "0x00000000", "0x00000004", "0x00000010", "0x00000020"
    };

    const int cacheSize = 64;
    const int blockSize = 4;
    const int numLines = cacheSize / blockSize;
    const int associativity = 2;
    const int numSets = numLines / associativity;

    // Each set has 2 lines: [tag, age]
    vector<vector<int>> tags(numSets, vector<int>(associativity, -1));
    vector<vector<int>> ages(numSets, vector<int>(associativity, -1));

    int hits = 0;
    int time = 0;

    for (int i = 0; i < trace.size(); i++) {
        int addr = stoi(trace[i].substr(2), nullptr, 16);
        int block = addr / blockSize;
        int set = block % numSets;
        bool hit = false;

        for (int j = 0; j < associativity; j++) {
            if (tags[set][j] == block) {
                hits++;
                ages[set][j] = time++;
                hit = true;
                break;
            }
        }

        if (!hit) {
            int replaceIndex = 0;
            if (ages[set][1] < ages[set][0]) replaceIndex = 1;
            tags[set][replaceIndex] = block;
            ages[set][replaceIndex] = time++;
        }
    }

    float hitRate = (float)hits / trace.size();
    cout << "2-Way Set Associative Cache (64B, 4B line, LRU)\n";
    cout << "Hits: " << hits << ", Accesses: " << trace.size() << ", Hit Rate: " << hitRate << endl;
    cout << "NEMROD CONTRERAS CDA3101 8/5/2025" <<endl;
    return 0;
}
