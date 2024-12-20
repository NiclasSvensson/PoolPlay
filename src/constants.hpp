#ifndef CONSTANTS
#define CONSTANTS

#include <unordered_map>

using namespace std;

const string INPUT_PATH = "../input/input.txt";
const string OUTPUT_PATH = "../output/output.txt";
const string STATS_PATH = "../output/stats.md";

const string REGEX_GAMES = R"((.+?)\s-\s(.+))";
const string REGEX_PERCENTS = R"(((\d+))%)";
const string REGEX_ODDS = R"(\d+,\d+)";

const string SIGNS = "1X2";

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

class CustomComparator {
    public:
        enum ComparisonMode {
            HIGHEST_PROBABILITY,
            LOWEST_PROBABILITY,
            LEINAD,
            EXCPECTED_VALUE,
            NICLAS
        };

        CustomComparator() {
            descriptions = {
                {HIGHEST_PROBABILITY, "Highest Probability"},
                {LOWEST_PROBABILITY, "Lowest Probability"},
                {LEINAD, "Leinad strategy"},
                {EXCPECTED_VALUE, "Highest Ev"},
                {NICLAS, "Niclas strategy"}
            };
        };

        bool operator()(const RowProperties& rp1, const RowProperties& rp2) {
            switch (mode) {
                case HIGHEST_PROBABILITY:
                    return rp1.probability > rp2.probability;
                case LOWEST_PROBABILITY:
                    return rp1.probability < rp2.probability;
                case LEINAD:
                    return rp1.probability * (rp1.expectedValue - 1) > rp2.probability * (rp2.expectedValue - 1);
                case EXCPECTED_VALUE:
                    return rp1.expectedValue > rp2.expectedValue;
                case NICLAS: {
                    int payoutTh = 50000;
                    if (rp1.payout >= payoutTh && rp2.payout < payoutTh) return true;   
                    return rp1.probability * (rp1.expectedValue - 1) > rp2.probability * (rp2.expectedValue - 1);
                }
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
    private:
        ComparisonMode mode;
        unordered_map<ComparisonMode, string> descriptions;
};

#endif