#include "permutations.hpp"

// Constructor
Permutations::Permutations(
        int budget,
        int parallelLevel,
        double rowsPlayed,
        Matrix peoplePercents,
        Matrix bettingOdds
) : budget(budget), parallelLevel(parallelLevel), rowsPlayed(rowsPlayed), peoplePercents(peoplePercents), bettingOdds(bettingOdds) {
    // Do nothing
}

// Find permutations sequentially
void Permutations::getPermutations(
    Matrix& row,
    int rowIndex,
    priority_queue<RowProperties, vector<RowProperties>, CompareRows>& pq,
    string str
) {
    if (rowIndex > row.getRows() - 1) {
        double probOdds = row.calculateProbability(bettingOdds);
        double probPeople = row.calculateProbability(peoplePercents);
        RowProperties rp = {str, probOdds, 0.7 / probPeople, 0.7 / probPeople * probOdds, rowsPlayed*probPeople};
        pq.push(rp);
        if (pq.size() > budget) {
            pq.pop();
        }
    } else {
        for (int c = 0; c < row.getCols(); ++c) {
            row.set(c, rowIndex, 1.0);
            getPermutations(row, rowIndex + 1, pq, str + "," + SIGNS[c]);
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
        vector<thread> childThreads;
        for (int c = 0; c < row.getCols(); ++c) {
            row.set(c, rowIndex, 1.0);
            childThreads.emplace_back([this, row, rowIndex, str, c]() { this->getPermutationsConcurrent(row, rowIndex + 1, str + "," + SIGNS[c]); });
            row.set(c, rowIndex, 0.0);
        }
        for (auto& child: childThreads) {
            child.join();
        }
    } else {
        priority_queue<RowProperties, vector<RowProperties>, CompareRows> lpq;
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
        priority_queue<RowProperties, vector<RowProperties>, CompareRows> lpq;
        getPermutations(row, 0, lpq);
        gpq = lpq;
    }
    auto end = chrono::high_resolution_clock::now();
    auto dur = chrono::duration_cast<chrono::milliseconds>(end - start);
    return dur.count();
}