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
#include "permutations.hpp"

using namespace std;
using namespace boost::program_options;

bool argParser(int argc, char* argv[], variables_map& vm) {
    options_description desc("Options:");
    desc.add_options()
        ("help,h", "Produce help message")
        ("parallel,p", value<bool>()->default_value(false)->implicit_value(true), "Thread the program for increased performance")
        ("budget,b", value<int>()->default_value(100), "Budget, how many rows to generate")
        ("jackpot,j", value<double>()->default_value(8000000.0), "Amount of rows played");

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
    Permutations per(vm["budget"].as<int>(), 3, vm["jackpot"].as<double>(), peoplePercents, bettingOdds);
    per.findRows(vm["parallel"].as<bool>());
    auto end = chrono::high_resolution_clock::now();
    auto dur = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << dur.count() << " ms lapsed" << endl;

    cout << "Writing to file..." << endl;
    FileWriter fw(OUTPUT_PATH);
    fw.writeToFile(per.gpq);

    return 0;
}