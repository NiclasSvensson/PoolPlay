#include "filewriter.hpp"

// Constructor
FileWriter::FileWriter(string outputPath) {
    outputFile = ofstream(outputPath);
}

// Writes the result to file
void FileWriter::writeToFile(priority_queue<RowProperties, vector<RowProperties>, CustomComparator> pq, string header) {
    outputFile << header << '\n';
    while (!pq.empty()) {
        outputFile << pq.top().row << '\n';
        pq.pop();
    }
}