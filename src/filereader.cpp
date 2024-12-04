#include "filereader.hpp"

// Open file and load the content into a string
FileReader::FileReader(string inputPath) {
    inputFile = ifstream(inputPath);
    ostringstream buffer;
    buffer << inputFile.rdbuf();
    content = buffer.str();
}

// Parse file, convert all numbers to double
void FileReader::parseFile() {
    vector<string> games;
    parseRegex(R"((.+?)\s-\s(.+))", games);
    for (auto e: games) {
        cout << e << endl;
    }
    vector<string> percent;
    parseRegex(R"(((\d+))%)", percent);
    for (auto p: percent) {
        cout << p << endl;
    }
    vector<string> odds;
    parseRegex(R"(\d+,\d+)", odds);
    for (auto o: odds) {
        cout << o << endl;
    }
}

// Matches regular expression and outputs all matches in vector
void FileReader::parseRegex(string ex, vector<string>& output) {
    regex rex(ex);
    auto begin = sregex_iterator(content.begin(), content.end(), rex);
    auto end = sregex_iterator();
    for (std::sregex_iterator i = begin; i != end; ++i) {
        smatch match = *i;
        output.push_back(match.str());
        //replace(match_str.begin(), match_str.end(), ',', '.');
        //double num = std::stod(match_str);
    }
}