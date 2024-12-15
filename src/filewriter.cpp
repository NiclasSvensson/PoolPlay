#include "filewriter.hpp"

// Constructor
FileWriter::FileWriter(string outputPath) {
    outputFile = ofstream(outputPath);
}

// Writes the result to file
void FileWriter::writeToFile(priority_queue<RowProperties, vector<RowProperties>, CustomComparator> pq, string header, bool print) {
    outputFile << header << '\n';
    if (print) {
        cout << std::left << setw(27) << "Row:"
        << "  " << setw(11) << "Pr:"
        << "  " << setw(16) << "Pay:"
        << "  " << setw(10) << "Ev:"
        << "  " << setw(10) << "Winners:"
        << endl;
    }
    while (!pq.empty()) {
        outputFile << pq.top().row << '\n';
        if (print) {
            cout << std::right << setw(27) << pq.top().row
                << "  " << setw(10) << fixed << setprecision(9) << pq.top().probability
                << "  " << setw(16) << fixed << setprecision(2) << pq.top().payout
                << "  " << setw(10) << fixed << setprecision(4) << pq.top().expectedValue
                << "  " << setw(10) << fixed << setprecision(2) << pq.top().numberWinners
                << endl;
        }
        pq.pop();
    }
}