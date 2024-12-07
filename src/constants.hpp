#ifndef CONSTANTS
#define CONSTANTS

using namespace std;

const string INPUT_PATH = "../input/input.txt";

const string REGEX_GAMES = R"((.+?)\s-\s(.+))";
const string REGEX_PERCENTS = R"(((\d+))%)";
const string REGEX_ODDS = R"(\d+,\d+)";

enum InputType {
  PERCENTS,
  DECIMAL
};

#endif