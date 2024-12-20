#include "filewriter.hpp"

// Constructor
FileWriter::FileWriter(int games): games(games) {
    outputFile = ofstream(OUTPUT_PATH);
    statsFile = ofstream(STATS_PATH);
    tableHeader = {"Row:", "Probability to win:", "Excpected pay:", "Excpected value:", "Number of winners:"};
    format = {games*2+1, 19, 14, 16, 18};
    precision = {0, 9, 0, 4, 0};
    line = "|:";
    for (int i = 0; i < format.size(); ++i)
        line += string(format[i] + 1, '-') + (i == 0 ? "|": ":|");
}

// Print stats of selected rows to terminal
template <typename T>
void FileWriter::printStats(vector<T>& vec, bool left) {
    int i = 0;
    statsFile << "| ";
    for (const auto& element : vec) {
        if (i == 0 || left) statsFile << std::left;
        else statsFile << std::right;
        std::visit([i, this](const auto& val) { this->statsFile << setw(this->format[i]) << fixed << setprecision(this->precision[i]) << val << " | "; }, element);
        ++i;
    }
    statsFile << endl;
}

// Writes the result to file
void FileWriter::writeToFile(priority_queue<RowProperties, vector<RowProperties>, CustomComparator> pq, string header, bool print) {
    outputFile << header << '\n';
    if (print) {
        printStats(tableHeader, true);
        statsFile << line << endl;
    }
    while (!pq.empty()) {
        outputFile << pq.top().row << '\n';
        if (print) {
            vector<variant<string, double>> stats = {pq.top().row, pq.top().probability, pq.top().payout, pq.top().expectedValue, pq.top().numberWinners};
            printStats(stats);
        }
        pq.pop();
    }
}