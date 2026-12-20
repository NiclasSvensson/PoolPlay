#ifndef FILEWRITER
#define FILEWRITER

#include <iostream>
#include <queue>
#include <fstream>
#include <iomanip>
#include <variant>

#include "constants.hpp"
#include "matrix.hpp"

using namespace std;

class FileWriter {
    private:
        ofstream outputFile;
        ofstream statsFile;
        vector<int> format;
        vector<int> precision;
        vector<variant<string>> tableHeader;
        int games;
        string line;
    public:
        FileWriter(int games);
        template <typename T>
        void printStats(vector<T>& vec, bool left=false);
        double writeToFile(priority_queue<RowProperties, vector<RowProperties>, CustomComparator> pq, Matrix& distributions, string header, bool print=false, bool printToTerminal=false);
};

//#include "filewriter.tpp"

#endif