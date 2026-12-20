#include <iostream>
#include <nlohmann/json.hpp>
#include <boost/program_options.hpp>

#include "constants.hpp"
#include "filereader.hpp"
#include "filewriter.hpp"
#include "matrix.hpp"
#include "webfetcher.hpp"
#include "permutations.hpp"
#include "printer.hpp"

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
        ("mode,m", value<int>()->default_value(0), modesArray)
        ("mask,M", value<bool>()->default_value(false)->implicit_value(true), "Input a mask for the PoolPlay\n")
        ("info,i", value<bool>()->default_value(false)->implicit_value(true), "Get info about PoolPlay\n")
        ("avail,a", value<bool>()->default_value(false)->implicit_value(true), "Get available games\n");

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

vector<string> readVector() {
    nlohmann::json jsonObject;
    cin >> jsonObject;
    vector<string> vec; vec.reserve(jsonObject.size()*jsonObject[0].size());
    for (auto row: jsonObject) {
        for (auto i: row) {
            vec.push_back(i ? "0" : "1");
        }
    }
    return vec;
}

// Main function
int main(int argc, char* argv[]) {
    Matrix peoplePercents, bettingOdds;
    variables_map vm;
    CustomComparator cc;

    if (argParser(argc, argv, vm, cc, peoplePercents.getRows())) return 0;

    Matrix mask(13, 3, 1);
    if (vm["mask"].as<bool>()){
        vector<string> maskVec = readVector();
        //cout << maskVec.size() << endl;
        mask.load(maskVec.size()/3, 3, maskVec, BOOLEAN);
    }

    Printer printer(vm["mask"].as<bool>(), vm["info"].as<bool>());

    if (vm["avail"].as<bool>()) {
        vector<string> availableGames;
        for (int i = 0; i < GAME_NAMES.size(); ++i) {
            WebFetcher wf(i);
            wf.getAvailableGames(availableGames);
        }
        printer.print(availableGames);
        return 0;
    }

    printer.print("PoolPlay!\n");

    double pot;
    if (vm["web"].as<bool>()){
        printer.print("Making web request...\n");
        WebFetcher wf(vm["game"].as<int>());
        vector<string> games(peoplePercents.getRows());
        wf.parseJSON(peoplePercents, bettingOdds, games, vm["omg"].as<int>());
        printer.print("Games:");
        printer.print(games);
        printer.print(peoplePercents);
        printer.print(bettingOdds);
        pot = wf.getPot();
        printer.print("\nPot: ", pot, 0);
    } else {
        printer.print("\nParsing file...\n");
        FileReader fr(INPUT_PATH);
        fr.parseFile(peoplePercents, bettingOdds);
    }

    if (vm["info"].as<bool>()) {
        return 0;
    }

    printer.print("Normalizing to probabilities...");
    peoplePercents.normalize(PERCENTS);
    bettingOdds.normalize(DECIMAL);

    printer.print("Generating permutations... ");
    Permutations per(vm["budget"].as<int>(), 3, vm["web"].as<bool>() ? pot : vm["pot"].as<double>(), vm["floor"].as<double>(), vm["ceil"].as<double>(), peoplePercents, bettingOdds, mask, cc);
    int timeLapsed = per.findRows(vm["quick"].as<bool>());
    printer.print("Time lapsed: ", timeLapsed);

    printer.print("Writing to file...");
    FileWriter fw(peoplePercents.getRows());
    Matrix distributions(peoplePercents.getRows(), peoplePercents.getCols());
    double probabilityToWin;
    if (vm["web"].as<bool>())
        probabilityToWin = fw.writeToFile(per.getRows(), distributions, vm["game"].as<int>() > 1 ? GAME_NAMES[vm["game"].as<int>()] + ",omg=" + to_string(vm["omg"].as<int>()) + ",insats=1" : GAME_NAMES[vm["game"].as<int>()], vm["print"].as<bool>(), vm["mask"].as<bool>());
    else
        probabilityToWin =fw.writeToFile(per.getRows(), distributions, vm["header"].as<string>(), vm["print"].as<bool>(), vm["mask"].as<bool>());

    printer.print("\nDistributions of signs:");
    distributions.normalize(PERCENTS);
    printer.print(distributions);
    printer.print("\nPrabability to win: ", probabilityToWin, 6);

    return 0;
}