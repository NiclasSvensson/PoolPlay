#ifndef CONSTANTS
#define CONSTANTS

#include <unordered_map>

using namespace std;

const string INPUT_PATH = "../input/input.txt";
// Relative to the repo's output/ folder, which is found from the executable's
// location (build/app -> ../output), so it does not depend on the working dir.
const string OUTPUT_DIR = "../output";
const string OUTPUT_PATH = "output.txt";
const string STATS_PATH = "stats.md";

const string REGEX_GAMES = R"((.+?)\s-\s(.+))";
const string REGEX_PERCENTS = R"(((\d+))%)";
const string REGEX_ODDS = R"(\d+,\d+)";

const string SIGNS = "1X2";

const vector<string> GAME_NAMES = {"stryktipset", "europatipset", "topptipset"};

enum InputType {
  PERCENTS,
  DECIMAL,
  INTEGER,
  DECIMAL_POINT,
  BOOLEAN
};

struct RowProperties {
    string row;
    double probability;
    double payout;
    double expectedValue;
    double numberWinners;
};

class CustomComparator {
    public:
        enum ComparisonMode {
            HIGHEST_PROBABILITY,
            LOWEST_PROBABILITY,
            LEINAD,
            EXCPECTED_VALUE,
        };

        CustomComparator() {
            descriptions = {
                {HIGHEST_PROBABILITY, "Highest Probability"},
                {LOWEST_PROBABILITY, "Lowest Probability"},
                {LEINAD, "Leinad strategy"},
                {EXCPECTED_VALUE, "Highest Ev"},
            };
        };

        bool operator()(const RowProperties& rp1, const RowProperties& rp2) {
            switch (mode) {
                case HIGHEST_PROBABILITY:
                    return rp1.probability > rp2.probability;
                case LOWEST_PROBABILITY:
                    return rp1.probability < rp2.probability;
                case LEINAD:
                    return rp1.probability * (rp1.expectedValue - risk) > rp2.probability * (rp2.expectedValue - risk);
                case EXCPECTED_VALUE:
                    return rp1.expectedValue > rp2.expectedValue;
                default:
                    return false; 
            }
        };

        void setMode(int modeValue) {
            if (descriptions.find(static_cast<ComparisonMode>(modeValue)) != descriptions.end())
                mode = static_cast<ComparisonMode>(modeValue);
        };

        string getAllDescriptions() const {
            string str = "";
            for (auto& pair: descriptions) {
                str = (to_string(pair.first) + ": " + pair.second + "\n") + str;
            }
            return str;
        };
        double getRisk() {
            return risk;
        };
        void setRisk(double r) {
            risk = r;
        };
    private:
        double risk;
        ComparisonMode mode;
        unordered_map<ComparisonMode, string> descriptions;
};

#endif