#include "filewriter.hpp"

// Constructor
FileWriter::FileWriter(string outputPath, int games): games(games) {
    outputFile = ofstream(outputPath);
    format = {games*2+1, 13, 12, 10, 8};
    precision = {0, 9, 0, 4, 0};
    tableHeader = {"Row:", "Pr:", "Pay:", "Ev:", "Winners:"};
    tableWidth = 1+5*3;
    for (int form: format) {
        tableWidth += form;
    }
    line = string(tableWidth, '-');
}

// Print stats of selected rows to terminal
template <typename T>
void FileWriter::printStats(vector<T>& vec, bool left) {
    int i = 0;
    cout << "| ";
    for (const auto& element : vec) {
        if (i == 0 || left) cout << std::left;
        else cout << std::right;
        std::visit([i, this](const auto& val) { cout << setw(this->format[i]) << fixed << setprecision(this->precision[i]) << val << " | "; }, element);
        ++i;
    }
    cout << endl;
}

// Writes the result to file
void FileWriter::writeToFile(priority_queue<RowProperties, vector<RowProperties>, CustomComparator> pq, string header, bool print) {
    outputFile << header << '\n';
    if (print) {
        cout << line << endl;
        printStats(tableHeader, true);
        cout << line << endl;
    }
    while (!pq.empty()) {
        outputFile << pq.top().row << '\n';
        if (print) {
            vector<variant<string, double>> stats = {pq.top().row, pq.top().probability, pq.top().payout, pq.top().expectedValue, pq.top().numberWinners};
            printStats(stats);
        }
        pq.pop();
    }
    if (print) {
        cout << line << endl;
    }
}