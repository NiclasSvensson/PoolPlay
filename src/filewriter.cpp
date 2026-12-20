#include "filewriter.hpp"

#include <filesystem>

namespace fs = std::filesystem;

// The repo's output/ folder, located relative to the running executable
static fs::path outputDir() {
    error_code ec;
    fs::path exe = fs::read_symlink("/proc/self/exe", ec);
    fs::path dir = ec ? fs::path(OUTPUT_DIR) : (exe.parent_path() / OUTPUT_DIR);
    dir = dir.lexically_normal();
    fs::create_directories(dir, ec);
    return dir;
}

// Constructor
FileWriter::FileWriter(int games): games(games) {
    const fs::path dir = outputDir();
    outputFile = ofstream(dir / OUTPUT_PATH);
    statsFile = ofstream(dir / STATS_PATH);
    if (!outputFile) cerr << "Could not open " << (dir / OUTPUT_PATH) << " for writing" << endl;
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
double FileWriter::writeToFile(priority_queue<RowProperties, vector<RowProperties>, CustomComparator> pq, Matrix& distributions, string header, bool print, bool printToTerminal) {
    outputFile << header << endl;
    if (print) {
        printStats(tableHeader, true);
        statsFile << line << endl;
    }
    double probabilityToWin = 0.0;
    while (!pq.empty()) {
        string row = pq.top().row;
        probabilityToWin += pq.top().probability;
        if (printToTerminal) cout << row << " " << pq.top().payout << endl;
        else outputFile << row << endl;
        if (print) {
            vector<variant<string, double>> stats = {pq.top().row, pq.top().probability, pq.top().payout, pq.top().expectedValue, pq.top().numberWinners};
            printStats(stats);
        }
        int i = 0;
        for (char c: row) {
            if (c == '1') {
                distributions.set(0, i, distributions.get(0, i) + 1);
                i += 1;
            } else if (c == 'X') {
                distributions.set(1, i, distributions.get(1, i) + 1);
                i += 1;
            } else if (c == '2') {
                distributions.set(2, i, distributions.get(2, i) + 1);
                i += 1;
            }
        }
        pq.pop();
    }
    return probabilityToWin;
}