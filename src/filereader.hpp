#ifndef FILEREADER
#define FILEREADER

#include <iostream>
#include <fstream>
#include <sstream>
#include <regex>

using namespace std;

class FileReader {
    private:
        ifstream inputFile;
        string content;
    public:
        FileReader(string inputPath);
        void parseFile();
        void parseRegex(string regex, vector<string>& output);
};

#endif