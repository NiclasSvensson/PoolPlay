#include <iostream>
#include <queue>
#include <thread>
#include <mutex>
#include <chrono>

#include "constants.hpp"
#include "filereader.hpp"
#include "filewriter.hpp"
#include "matrix.hpp"

using namespace std;

priority_queue<RowProperties, vector<RowProperties>, CompareRows> pq;
std::mutex pqMutex;

void getPermutations(
    Matrix& row,
    Matrix& peoplePercents,
    Matrix& bettingOdds,
    int rowIndex,
    bool parallel,
    string str = "E"
)
{
    if (rowIndex > row.getRows() - 1) {
        double probOdds = row.calculateProbability(bettingOdds);
        double probPeople = row.calculateProbability(peoplePercents);
        RowProperties rp = {str, probOdds, 0.7 / probPeople, 0.7 / probPeople * probOdds, ROWS_PLAYED*probPeople};
        if (parallel) {
            {
                lock_guard<mutex> lock(pqMutex); // Lock the mutex
                pq.push(rp);
                if (pq.size() > ROWS_TO_PLAY) {
                    pq.pop();
                }
            }
        } else {
            pq.push(rp);
            if (pq.size() > ROWS_TO_PLAY) {
                pq.pop();
            }
        }
    } else {
        for (int c = 0; c < row.getCols(); ++c) {
            row.set(c, rowIndex, 1.0);
            getPermutations(row, peoplePercents, bettingOdds, rowIndex + 1, parallel, str + "," + SIGNS[c]);
            row.set(c, rowIndex, 0.0);
        }
    }
}

void getPermutationsConcurrent(
    Matrix row,
    Matrix peoplePercents,
    Matrix bettingOdds,
    int rowIndex,
    bool parallel,
    string str = "E"
)
{
    if (rowIndex < 2) {
        vector<thread> childThreads;
        for (int c = 0; c < row.getCols(); ++c) {
            row.set(c, rowIndex, 1.0);
            childThreads.emplace_back(getPermutationsConcurrent, row, peoplePercents, bettingOdds, rowIndex + 1, parallel, str + "," + SIGNS[c]);
            row.set(c, rowIndex, 0.0);
        }
        for (auto& child: childThreads) {
            child.join();
        }
    } else {
        for (int c = 0; c < row.getCols(); ++c) {
            row.set(c, rowIndex, 1.0);
            getPermutations(row, peoplePercents, bettingOdds, rowIndex + 1, parallel, str + "," + SIGNS[c]);
            row.set(c, rowIndex, 0.0);
        }
    }
}

int main() {
    cout << "PoolPlay starting..." << endl;

    cout << "Parsing file..." << endl;
    Matrix peoplePercents, bettingOdds;
    FileReader fr(INPUT_PATH);
    fr.parseFile(peoplePercents, bettingOdds);

    cout << "Normalizing to probabilities..." << endl;
    peoplePercents.normalize();
    bettingOdds.normalize();

    cout << "Generating permutations... " << flush;
    auto start = chrono::high_resolution_clock::now();
    Matrix row(peoplePercents.getRows(), peoplePercents.getCols());
    if (true)
        getPermutations(row, peoplePercents, bettingOdds, 0, false);
    else
        getPermutationsConcurrent(row, peoplePercents, bettingOdds, 0, true);
    auto end = std::chrono::high_resolution_clock::now();
    auto dur = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    cout << dur.count() << " ms lapsed" << endl;

    cout << "Writing to file..." << endl;
    FileWriter fw(OUTPUT_PATH);
    fw.writeToFile(pq);

    return 0;
}