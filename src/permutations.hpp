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
        const Matrix peoplePercents, bettingOdds;
        mutex pqMutex;
        int budget;
        int parallelLevel;
        double rowsPlayed;
        priority_queue<RowProperties, vector<RowProperties>, CompareRows> gpq;
    public:
        Permutations(
            int budget,
            int parallelLevel,
            double rowsPlayed,
            Matrix peoplePercents,
            Matrix bettingOdds
        );
        void getPermutations(
            Matrix& row,
            int rowIndex,
            priority_queue<RowProperties, vector<RowProperties>, CompareRows>& lpq,
            string str = "E"
        );
        void getPermutationsConcurrent(
            Matrix row,
            int rowIndex,
            string str = "E"
        );
        int findRows(bool concurrent);
        priority_queue<RowProperties, vector<RowProperties>, CompareRows> getRows();

};

#endif