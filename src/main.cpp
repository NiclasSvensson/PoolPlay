#include <iostream>
#include <queue>
#include <thread>
#include <mutex>
#include <chrono>
#include <boost/program_options.hpp>

#include "constants.hpp"
#include "filereader.hpp"
#include "filewriter.hpp"
#include "matrix.hpp"

using namespace std;
using namespace boost::program_options;

priority_queue<RowProperties, vector<RowProperties>, CompareRows> gpq;
mutex pqMutex;

void getPermutations(
    Matrix& row,
    const Matrix& peoplePercents,
    const Matrix& bettingOdds,
    int rowIndex,
    priority_queue<RowProperties, vector<RowProperties>, CompareRows>& pq,
    string str = "E"
)
{
    if (rowIndex > row.getRows() - 1) {
        double probOdds = row.calculateProbability(bettingOdds);
        double probPeople = row.calculateProbability(peoplePercents);
        RowProperties rp = {str, probOdds, 0.7 / probPeople, 0.7 / probPeople * probOdds, ROWS_PLAYED*probPeople};
        pq.push(rp);
        if (pq.size() > ROWS_TO_PLAY) {
            pq.pop();
        }
    } else {
        for (int c = 0; c < row.getCols(); ++c) {
            row.set(c, rowIndex, 1.0);
            getPermutations(row, peoplePercents, bettingOdds, rowIndex + 1, pq, str + "," + SIGNS[c]);
            row.set(c, rowIndex, 0.0);
        }
    }
}

void getPermutationsConcurrent(
    Matrix row,
    Matrix peoplePercents,
    Matrix bettingOdds,
    int rowIndex,
    string str = "E"
)
{
    if (rowIndex < 3) {
        vector<thread> childThreads;
        for (int c = 0; c < row.getCols(); ++c) {
            row.set(c, rowIndex, 1.0);
            childThreads.emplace_back(getPermutationsConcurrent, row, peoplePercents, bettingOdds, rowIndex + 1, str + "," + SIGNS[c]);
            row.set(c, rowIndex, 0.0);
        }
        for (auto& child: childThreads) {
            child.join();
        }
    } else {
        priority_queue<RowProperties, vector<RowProperties>, CompareRows> lpq;
        for (int c = 0; c < row.getCols(); ++c) {
            row.set(c, rowIndex, 1.0);
            getPermutations(row, peoplePercents, bettingOdds, rowIndex + 1, lpq, str + "," + SIGNS[c]);
            row.set(c, rowIndex, 0.0);
        }
        {
            lock_guard<mutex> lock(pqMutex);
            while (!lpq.empty()) {
                gpq.push(lpq.top());
                lpq.pop();
                if (gpq.size() > ROWS_TO_PLAY) {
                    gpq.pop();
                }
            }
        }
    }
}

bool argParser(int argc, char* argv[], variables_map& vm) {
    options_description desc("Options:");
    desc.add_options()
        ("help,h", "produce help message")
        ("parallel,p", value<bool>()->default_value(false)->implicit_value(true), "thread the program for increased performance");

    store(parse_command_line(argc, argv, desc), vm);
    notify(vm);

    if (vm.count("help")) {
        std::cout << desc << endl;
        return true;
    }

    return false;
}

int main(int argc, char* argv[]) {
    cout << "PoolPlay starting..." << endl;

    cout << "Parsing arguments..." << endl;
    variables_map vm;
    if (argParser(argc, argv, vm)) return 0;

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
    if (!vm["parallel"].as<bool>()) {
        priority_queue<RowProperties, vector<RowProperties>, CompareRows> lpq;
        getPermutations(row, peoplePercents, bettingOdds, 0, lpq);
        gpq = lpq;
    } else {
        getPermutationsConcurrent(row, peoplePercents, bettingOdds, 0);
    }
    auto end = chrono::high_resolution_clock::now();
    auto dur = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << dur.count() << " ms lapsed" << endl;

    cout << "Writing to file..." << endl;
    FileWriter fw(OUTPUT_PATH);
    fw.writeToFile(gpq);

    return 0;
}