#ifndef PERMUTATIONS
#define PERMUTATIONS

#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <thread>
#include <mutex>
#include <chrono>

#include "constants.hpp"
#include "matrix.hpp"

using namespace std;

class Permutations{
    private:
        const Matrix peoplePercents, bettingOdds, mask;
        mutex pqMutex;
        int budget, parallelLevel;
        double rowsPlayed, floor, ceil, percentage;
        priority_queue<RowProperties, vector<RowProperties>, CustomComparator> gpq;
        CustomComparator cc;
    public:
        Permutations(
            int budget,
            int parallelLevel,
            double rowsPlayed,
            double floor,
            double ceil,
            Matrix peoplePercents,
            Matrix bettingOdds,
            Matrix mask,
            CustomComparator cc
        );
        void getPermutations(
            Matrix& row,
            int rowIndex,
            priority_queue<RowProperties, vector<RowProperties>, CustomComparator>& lpq,
            string str = "E"
        );
        void getPermutationsConcurrent(
            Matrix row,
            int rowIndex,
            string str = "E"
        );
        int findRows(bool concurrent);
        priority_queue<RowProperties, vector<RowProperties>, CustomComparator> getRows();

};

#endif