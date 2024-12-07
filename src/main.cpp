#include <iostream>

#include "constants.hpp"
#include "filereader.hpp"
#include "matrix.hpp"

int main() {
    std::cout << "PoolPlay starts..." << std::endl;

    Matrix peoplePercents, bettingOdds;

    FileReader fr(INPUT_PATH);
    fr.parseFile(peoplePercents, bettingOdds);

    peoplePercents.print();
    bettingOdds.print();

    return 0;
}