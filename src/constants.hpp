#ifndef CONSTANTS
#define CONSTANTS

using namespace std;

const string INPUT_PATH = "../input/input.txt";
const string OUTPUT_PATH = "../output/output.txt";

const string REGEX_GAMES = R"((.+?)\s-\s(.+))";
const string REGEX_PERCENTS = R"(((\d+))%)";
const string REGEX_ODDS = R"(\d+,\d+)";

const string SIGNS = "1X2";

const int ROWS_TO_PLAY = 100;
const int PARALLEL_LEVEL = 4;

const double ROWS_PLAYED = 8000000;

enum InputType {
  PERCENTS,
  DECIMAL
};

struct RowProperties {
    string row;
    double probability;
    double payout;
    double expectedValue;
    double numberWinners;
};

struct CompareRows {
    bool operator()(const RowProperties& rp1, const RowProperties& rp2) {
        return rp1.probability < rp2.probability;
    }
};

#endif