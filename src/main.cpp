#include <iostream>
#include <boost/program_options.hpp>

#include "constants.hpp"
#include "filereader.hpp"
#include "filewriter.hpp"
#include "matrix.hpp"
#include "permutations.hpp"

using namespace std;
using namespace boost::program_options;

// Funtion that parses arguments from terminal prompt
bool argParser(int argc, char* argv[], variables_map& vm, CustomComparator& cc) {
    string modes = cc.getAllDescriptions();
    char charArray[modes.size() + 1];
    strcpy(charArray, modes.c_str());
    
    options_description desc("Options");
    desc.add_options()
        ("help,h", "Produce help message")
        ("header,H", value<string>()->default_value("header"), "File header example: Topptipset,Omg=3254,Insats=1")
        ("parallel,p", value<bool>()->default_value(false)->implicit_value(true), "Thread the program for increased performance")
        ("print,P", value<bool>()->default_value(false)->implicit_value(true), "Print all rows")
        ("budget,b", value<int>()->default_value(100), "Budget, how many rows to generate")
        ("jackpot,j", value<double>()->default_value(2965000.0), "Amount of rows played")
        ("mode,m", value<int>()->default_value(0), charArray);

    store(parse_command_line(argc, argv, desc), vm);
    notify(vm);

    if (vm.count("help")) {
        std::cout << desc << endl;
        return true;
    }
    cc.setMode(vm["mode"].as<int>());
    return false;
}

// Main function
int main(int argc, char* argv[]) {
    cout << "PoolPlay!" << endl;
    variables_map vm;
    CustomComparator cc;
    if (argParser(argc, argv, vm, cc)) return 0;

    cout << "Parsing file..." << endl;
    Matrix peoplePercents, bettingOdds;
    FileReader fr(INPUT_PATH);
    fr.parseFile(peoplePercents, bettingOdds);

    cout << "Normalizing to probabilities..." << endl;
    peoplePercents.normalize(PERCENTS);
    bettingOdds.normalize(DECIMAL);

    cout << "Generating permutations... " << flush;
    Permutations per(vm["budget"].as<int>(), 3, vm["jackpot"].as<double>(), peoplePercents, bettingOdds, cc);
    cout << per.findRows(vm["parallel"].as<bool>()) << " ms lapsed" << endl;

    cout << "Writing to file..." << endl;
    FileWriter fw(OUTPUT_PATH, peoplePercents.getRows());
    fw.writeToFile(per.getRows(), vm["header"].as<string>(), vm["print"].as<bool>());

    return 0;
}