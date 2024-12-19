#ifndef FILEWRITER
#define FILEWRITER

#include <iostream>
#include <queue>
#include <fstream>
#include <iomanip>
#include <variant>

#include "constants.hpp"

using namespace std;

class FileWriter {
    private:
        ofstream outputFile;
        vector<int> format;
        vector<int> precision;
        vector<variant<string>> tableHeader;
        int tableWidth;
        string line;
    public:
        FileWriter(string outputPath);
        template <typename T>
        void printStats(vector<T>& vec);
        void writeToFile(priority_queue<RowProperties, vector<RowProperties>, CustomComparator> pq, string header, bool print=false);
};

//#include "filewriter.tpp"

#endif