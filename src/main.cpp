#include <iostream>
#include <boost/program_options.hpp>

#include "constants.hpp"
#include "filereader.hpp"
#include "filewriter.hpp"
#include "matrix.hpp"
#include "webfetcher.hpp"
#include "permutations.hpp"

using namespace std;
using namespace boost::program_options;

// Funtion that parses arguments from terminal prompt
bool argParser(int argc, char* argv[], variables_map& vm, CustomComparator& cc, int games) {
    string gameNames = "";
    for (int i = 0; i < GAME_NAMES.size(); ++i) {
        gameNames += (to_string(i) + ": " + GAME_NAMES[i] + "\n");
    }
    char gamesArray[gameNames.size() + 1];
    strcpy(gamesArray, gameNames.c_str());

    string modes = cc.getAllDescriptions();
    char modesArray[modes.size() + 1];
    strcpy(modesArray, modes.c_str());
    
    options_description desc("Options");
    desc.add_options()
        ("help,h", "Produce help message\n")
        ("header,H", value<string>()->default_value("Stryktipset"), "Example: Topptipset,Omg=3254,Insats=1\n")
        ("web,w", value<bool>()->default_value(false)->implicit_value(true), "Fetch data by web request\n")
        ("quick,q", value<bool>()->default_value(false)->implicit_value(true), "Quick mode\n")
        ("print,P", value<bool>()->default_value(false)->implicit_value(true), "Print stats to stats.md\n")
        ("budget,b", value<int>()->default_value(100), "How many rows to generate\n")
        ("pot,p", value<double>()->default_value(games < 10 ? 1500000 : 20000000), "Amount of rows played\n")
        ("floor,f", value<double>()->default_value(0), "Least amount of money to win\n")
        ("ceil,c", value<double>()->default_value(10000000), "Most amount of money to win\n")
        ("risk,r", value<double>()->default_value(0), "Set risk for 'Leinad Strategy', set between -1.0 (low) and 1.0 (high)\n")
        ("game,g", value<int>()->default_value(0), gamesArray)
        ("omg,o", value<int>()->default_value(-1), "If '-g' > 1, set 'omg'\n")
        ("mode,m", value<int>()->default_value(0), modesArray);

    store(parse_command_line(argc, argv, desc), vm);
    notify(vm);

    if (vm.count("help")) {
        cout << desc << endl;
        return true;
    }
    if (vm["web"].as<bool>()) {
        if (vm["game"].as<int>() >= 2 && vm["omg"].as<int>() == -1) {
            cout << "You must set an 'omg' when selecting '-g' > 1" << endl;
            return true;
        }
        if (vm["game"].as<int>() < 0 || vm["game"].as<int>() >= GAME_NAMES.size()) {
            cout << "The game setting is invalid." << endl;
            return true;
        }
        if (vm["omg"].as<int>() != -1 && vm["game"].as<int>() < 2) {
            cout << "Do not set 'omg' when selecting -g' > 1" << endl;
            return true;
        }
    }

    cc.setMode(vm["mode"].as<int>());
    cc.setRisk(vm["risk"].as<double>());
    return false;
}

// Main function
int main(int argc, char* argv[]) {
    cout << "PoolPlay!\n" << endl;
    
    Matrix peoplePercents, bettingOdds;
    variables_map vm;
    CustomComparator cc;
    if (argParser(argc, argv, vm, cc, peoplePercents.getRows())) return 0;

    double pot;
    if (vm["web"].as<bool>()){
        cout << "Making web request..." << endl;
        WebFetcher wf(vm["game"].as<int>());
        vector<string> games(peoplePercents.getRows());
        wf.parseJSON(peoplePercents, bettingOdds, games, vm["omg"].as<int>());
        cout << "\nGames:" << endl;
        for (string g: games) {
            cout << g << endl;
        }
        cout << endl;
        pot = wf.getPot();
        cout << fixed << std::setprecision(0) << "The pot is currently " << pot << " kr!\n" << endl;
    } else {
        cout << "Parsing file..." << endl;
        FileReader fr(INPUT_PATH);
        fr.parseFile(peoplePercents, bettingOdds);
    }
    //peoplePercents.print();
    //cout << endl;
    //bettingOdds.print();

    cout << "Normalizing to probabilities..." << endl;
    peoplePercents.normalize(PERCENTS);
    bettingOdds.normalize(DECIMAL);

    cout << "Generating permutations... " << flush;
    Permutations per(vm["budget"].as<int>(), 3, vm["web"].as<bool>() ? pot : vm["pot"].as<double>(), vm["floor"].as<double>(), vm["ceil"].as<double>(), peoplePercents, bettingOdds, cc);
    cout << per.findRows(vm["quick"].as<bool>()) << " ms lapsed" << endl;

    cout << "Writing to file..." << endl;
    FileWriter fw(peoplePercents.getRows());
    Matrix distributions(peoplePercents.getRows(), peoplePercents.getCols());
    double probabilityToWin;
    if (vm["web"].as<bool>())
        probabilityToWin = fw.writeToFile(per.getRows(), distributions, vm["game"].as<int>() > 1 ? GAME_NAMES[vm["game"].as<int>()] + ",omg=" + to_string(vm["omg"].as<int>()) + ",insats=1" : GAME_NAMES[vm["game"].as<int>()], vm["print"].as<bool>());
    else
        probabilityToWin =fw.writeToFile(per.getRows(), distributions, vm["header"].as<string>(), vm["print"].as<bool>());

    cout << "\nDistributions of signs:" << endl;
    distributions.normalize(PERCENTS);
    distributions.print();
    cout << std::fixed << std::setprecision(6) << "\nPrabability to win: " << probabilityToWin << endl;

    return 0;
}