#ifndef FILEWRITER
#define FILEWRITER

#include <iostream>
#include <queue>
#include <fstream>
#include <iomanip>

#include "constants.hpp"

using namespace std;

class FileWriter {
    private:
        ofstream outputFile;
    public:
        FileWriter(string outputPath);
        void writeToFile(priority_queue<RowProperties, vector<RowProperties>, CustomComparator> pq, string header, bool print=false);
};

#endif