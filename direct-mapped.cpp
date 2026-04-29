#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<string> trace = {
        "0x00000000", "0x00000006", "0x00000010", "0x00000030",
        "0x00000000", "0x00000010", "0x00000024", "0x00000050",
        "0x00000000", "0x00000006", "0x00000010", "0x00000030"
    };

    const int cacheSize = 64;
    const int blockSize = 4;
    const int numLines = cacheSize / blockSize;

    vector<int> cache(numLines, -1);

    int hits = 0;
    for (int i = 0; i < trace.size(); i++) {
        int address = stoi(trace[i].substr(2), nullptr, 16);
        int blockNumber = address / blockSize;
        int index = blockNumber % numLines;

        if (cache[index] == blockNumber) {
            hits++;
        } else {
            cache[index] = blockNumber;
        }
    }

    float hitRate = (float)hits / trace.size();
    cout << "Direct-Mapped Cache (64B, 4B line, LRU)\n";
    cout << "Hits: " << hits << ", Accesses: " << trace.size() << ", Hit Rate: " << hitRate << endl;
    cout << "NEMROD CONTRERAS CDA3101 8/5/2025" <<endl;
    return 0;
}
