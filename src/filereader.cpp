#include "filereader.hpp"

// Open file and load the content into a string
FileReader::FileReader(string inputPath) {
    inputFile = ifstream(inputPath);
    ostringstream buffer;
    buffer << inputFile.rdbuf();
    content = buffer.str();
}

// Parse file, convert all numbers to double
void FileReader::parseFile(Matrix& peoplePercents, Matrix& bettingOdds) {
    vector<string> games, percents, odds;
    parseRegex(REGEX_GAMES, games);
    parseRegex(REGEX_PERCENTS, percents);
    parseRegex(REGEX_ODDS, odds);

    peoplePercents.load(games.size(), percents.size() / games.size(), percents, PERCENTS);
    bettingOdds.load(games.size(), odds.size() / games.size(), odds, DECIMAL);
}

// Matches regular expression and outputs all matches in vector
void FileReader::parseRegex(string ex, vector<string>& output) {
    regex rex(ex);
    auto begin = sregex_iterator(content.begin(), content.end(), rex);
    auto end = sregex_iterator();
    for (std::sregex_iterator i = begin; i != end; ++i) {
        smatch match = *i;
        output.push_back(match.str());
    }
}