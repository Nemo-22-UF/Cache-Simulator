#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<string> trace = {
        "0x00000000", "0x00000008", "0x00000011", "0x00000050",
        "0x00000000", "0x00000011", "0x00000024", "0x00000060",
        "0x00000000", "0x00000008", "0x00000011", "0x00000030"
    };

    const int cacheSize = 32;
    const int blockSize = 2;
    const int numLines = cacheSize / blockSize;

    vector<int> tags(numLines, -1);
    vector<int> ages(numLines, -1);

    int hits = 0;
    int time = 0;

    for (int i = 0; i < trace.size(); i++) {
        int addr = stoi(trace[i].substr(2), nullptr, 16);
        int block = addr / blockSize;
        bool hit = false;

        for (int j = 0; j < numLines; j++) {
            if (tags[j] == block) {
                hits++;
                ages[j] = time++;
                hit = true;
                break;
            }
        }

        if (!hit) {
            int replaceIndex = 0;
            int minAge = ages[0];
            for (int j = 1; j < numLines; j++) {
                if (ages[j] < minAge) {
                    minAge = ages[j];
                    replaceIndex = j;
                }
            }
            tags[replaceIndex] = block;
            ages[replaceIndex] = time++;
        }
    }

    float hitRate = (float)hits / trace.size();
    cout << "Fully Associative Cache (64B, 4B line, LRU)\n";
    cout << "Hits: " << hits << ", Accesses: " << trace.size() << ", Hit Rate: " << hitRate << endl;
    cout << "NEMROD CONTRERAS CDA3101 8/5/2025" <<endl;
    return 0;
}
