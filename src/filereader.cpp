#include "filereader.hpp"

FileReader::FileReader(string inputPath) {
    inputFile = ifstream(inputPath);
    ostringstream buffer;
    buffer << inputFile.rdbuf();
    content = buffer.str();
}

void FileReader::parseFile() {
    regex numberRegex(R"([-+]?\d*\,?\d+)");
    auto numbersBegin = sregex_iterator(content.begin(), content.end(), numberRegex);
    auto numbersEnd = sregex_iterator();
    for (std::sregex_iterator i = numbersBegin; i != numbersEnd; ++i) {
        smatch match = *i;
        string match_str = match.str();
        replace(match_str.begin(), match_str.end(), ',', '.');
        double num = std::stod(match_str);
    }
}