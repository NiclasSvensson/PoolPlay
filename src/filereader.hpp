#ifndef FILEREADER
#define FILEREADER

#include <iostream>
#include <fstream>
#include <sstream>
#include <regex>

#include "constants.hpp"
#include "matrix.hpp"

using namespace std;

class FileReader {
    private:
        ifstream inputFile;
        string content;
    public:
        FileReader(string inputPath);
        void parseFile(Matrix& peoplePercents, Matrix& bettingOdds);
        void parseRegex(string regex, vector<string>& output);
};

#endif