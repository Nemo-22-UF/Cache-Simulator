#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>
using namespace std;

string getBinary(char hex) {
    if (hex=='0') return "0000";
    if (hex=='1') return "0001";
    if (hex=='2') return "0010";
    if (hex=='3') return "0011";
    if (hex=='4') return "0100";
    if (hex=='5') return "0101";
    if (hex=='6') return "0110";
    if (hex=='7') return "0111";
    if (hex=='8') return "1000";
    if (hex=='9') return "1001";
    if ((hex=='a')||(hex=='A')) return "1010";
    if ((hex=='b')||(hex=='B')) return "1011";
    if ((hex=='c')||(hex=='C')) return "1100";
    if ((hex=='d')||(hex=='D')) return "1101";
    if ((hex=='e')||(hex=='E')) return "1110";
    if ((hex=='f')||(hex=='F')) return "1111";
    return "";
}

int getTag(string addr, int tagSize) {
    string tagBinary;
    int tag=0;
    string extra;
    int numHex = tagSize/4;
    int numExtra = tagSize % 4;
    int i;
    for (i=0; i<numHex; i++)
        tagBinary += getBinary(addr[i+2]);
    if (numExtra > 0) {
        extra = getBinary(addr[i+2]);
        for (int j = 0; j<numExtra; j++)
            tagBinary+=extra[j];
    }
    int multiplier=1;
    for (i=tagSize-1;i>=0; i--) {
        if (tagBinary[i]=='1')
            tag+=multiplier;
        multiplier *= 2;
    }
    return tag;
}

int getSet(string addr, int tagsize, int setsize) {
    int set=0;
    string binaryAddress;
    string setBinary;
    for (int i=0; i<8; i++)
        binaryAddress+=getBinary(addr[i+2]);
    for (int i=0; i<setsize; i++)
        setBinary += binaryAddress[tagsize+i];
    int multiplier=1;
    for (int i=setsize-1; i>=0; i--) {
        if (setBinary[i]=='1')
            set+=multiplier;
        multiplier *=2;
    }
    return set;
}

bool checkCache(int set, int setSizeExp, vector<vector<int>> &cache, int tag, int counter, int lru) {
    if (!setSizeExp) {
        if (cache[set][0] == tag) {
            cache[set][1]=counter;
            return true;
        } else {
            cache[set][0]=tag;
            cache[set][1]=counter;
            return false;
        }
    }

    float setSize = pow(2, setSizeExp);
    int j = set * setSize;
    int emptySpot = -1;
    int smallestCounter = -1;
    int lineToReplace = -1;

    for (int i = 0; i < setSize; i++) {
        if (cache[i + j][0] == tag) {
            if (lru)
                cache[i + j][1] = counter;
            return true;
        } else if (cache[i + j][0] == -1) {
            emptySpot = i + j;
        } else if (smallestCounter == -1 || cache[i + j][1] < smallestCounter) {
            smallestCounter = cache[i + j][1];
            lineToReplace = i + j;
        }
    }

    if (emptySpot != -1) {
        cache[emptySpot][0] = tag;
        cache[emptySpot][1] = counter;
    } else {
        cache[lineToReplace][0] = tag;
        cache[lineToReplace][1] = counter;
    }
    return false;
}

int main() {
    // ⚙️ Hardcoded configuration:
    int cacheSizeExp = 4;     // 2^4 = 16 bytes total cache
    int lineSizeExp = 2;      // 2^2 = 4 bytes per line
    int setSizeExp = 0;       // 0 = direct-mapped
    int lru = 1;              // 1 = LRU, 0 = FIFO

    // ⚙️ You can change the file path here:
    string filename = "C:/Users/contr/CLionProjects/CDA3101/memory_trace.txt";

    int numLinesExp = cacheSizeExp - lineSizeExp;
    int numSetsExp = numLinesExp - setSizeExp;
    int tagsize = 32 - numSetsExp - lineSizeExp;
    int numLines = pow(2, numLinesExp);

    vector<vector<int>> cache(numLines, vector<int>(2, -1));

    ifstream newfile(filename);
    if (!newfile.is_open()) {
        cerr << "❌ Error: Could not open file '" << filename << "'" << endl;
        return 1;
    }

    string ls, addr, bytes;
    int counter = 0;
    int numhits = 0;

    while (!newfile.eof()) {
        getline(newfile, ls, ' ');
        getline(newfile, addr, ' ');
        int tag = getTag(addr, tagsize);
        int set = (numSetsExp == 0) ? 0 : getSet(addr, tagsize, numSetsExp);

        if (checkCache(set, setSizeExp, cache, tag, counter, lru)) {
            numhits++;
        }

        getline(newfile, bytes);
        counter++;
    }

    float hitrate = (float) numhits / (float) counter;
    cout << "Hits " << numhits << " accesses " << counter << " hit rate " << hitrate << endl;

    return 0;
}
