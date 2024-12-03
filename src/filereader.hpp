#ifndef FILEREADER
#define FILEREADER

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <regex>

using namespace std;

class FileReader {
    private:
        ifstream inputFile;
        string content;
    public:
        FileReader(string inputPath);
        void parseFile();
};

#endif