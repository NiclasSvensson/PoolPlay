#include "permutations.hpp"

// Constructor
Permutations::Permutations(
        int budget,
        int parallelLevel,
        double rowsPlayed,
        double cap,
        Matrix peoplePercents,
        Matrix bettingOdds,
        CustomComparator cc
) : budget(budget), parallelLevel(parallelLevel), rowsPlayed(rowsPlayed), cap(cap), peoplePercents(peoplePercents), bettingOdds(bettingOdds), cc(cc) {
    percentage = peoplePercents.getRows() == 13 ? 0.4 : 0.7;
    gpq = priority_queue<RowProperties, vector<RowProperties>, CustomComparator>(cc);
}

// Find permutations sequentially
void Permutations::getPermutations(
    Matrix& row,
    int rowIndex,
    priority_queue<RowProperties, vector<RowProperties>, CustomComparator>& lpq,
    string str
) {
    if (rowIndex > row.getRows() - 1) {
        double probOdds = row.calculateProbability(bettingOdds);
        double probPeople = row.calculateProbability(peoplePercents);
        RowProperties rp = {str, probOdds, min(percentage / probPeople, percentage*rowsPlayed), percentage / probPeople * probOdds, rowsPlayed*probPeople};
        if (rp.payout < cap) return;
        lpq.push(rp);
        if (lpq.size() > budget) {
            lpq.pop();
        }
    } else {
        for (int c = 0; c < row.getCols(); ++c) {
            //if (rowIndex == 0 && c != 2) continue;
            //if (rowIndex == 0 && c != 2) continue;
            //if (rowIndex == 1 && c != 2) continue;
            //if (rowIndex == 0 && c == 0) continue;
            //if (rowIndex == 12 && c != 2) continue;
            //if (rowIndex == 11 && c == 0) continue;
            //if (rowIndex == 10 && c != 0) continue;
            //if (rowIndex == 5 && c != 2) continue;
            //if (rowIndex == 12 && c == 0) continue;
            //if (rowIndex == 2 && c != 0) continue;
            //if (rowIndex == 4 && c != 0) continue;
            //if (rowIndex == 1 && c == 2) continue;
            row.set(c, rowIndex, 1.0);
            getPermutations(row, rowIndex + 1, lpq, str + "," + SIGNS[c]);
            row.set(c, rowIndex, 0.0);
        }
    }
}

// Find permutations concurrently
void Permutations::getPermutationsConcurrent(
    Matrix row,
    int rowIndex,
    string str
) {
    if (rowIndex < parallelLevel) {
        vector<thread> threads;
        for (int c = 0; c < row.getCols(); ++c) {
            row.set(c, rowIndex, 1.0);
            threads.emplace_back([this, row, rowIndex, str, c]() { this->getPermutationsConcurrent(row, rowIndex + 1, str + "," + SIGNS[c]); });
            row.set(c, rowIndex, 0.0);
        }
        for (auto& thread: threads) {
            thread.join();
        }
    } else {
        priority_queue<RowProperties, vector<RowProperties>, CustomComparator> lpq(cc);
        for (int c = 0; c < row.getCols(); ++c) {
            row.set(c, rowIndex, 1.0);
            getPermutations(row, rowIndex + 1, lpq, str + "," + SIGNS[c]);
            row.set(c, rowIndex, 0.0);
        }
        {
            lock_guard<mutex> lock(pqMutex);
            while (!lpq.empty()) {
                gpq.push(lpq.top());
                lpq.pop();
                if (gpq.size() > budget) {
                    gpq.pop();
                }
            }
        }
    }
}

// Brute force the pool game
int Permutations::findRows(bool concurrent) {
    Matrix row(peoplePercents.getRows(), peoplePercents.getCols());
    auto start = chrono::high_resolution_clock::now();
    if (concurrent) {
        getPermutationsConcurrent(row, 0);
    } else {
        priority_queue<RowProperties, vector<RowProperties>, CustomComparator> lpq(cc);
        getPermutations(row, 0, lpq);
        gpq = lpq;
    }
    auto end = chrono::high_resolution_clock::now();
    auto dur = chrono::duration_cast<chrono::milliseconds>(end - start);
    return dur.count();
}

// Get the best rows according to the set strategy
priority_queue<RowProperties, vector<RowProperties>, CustomComparator> Permutations::getRows() {
    return gpq;
}