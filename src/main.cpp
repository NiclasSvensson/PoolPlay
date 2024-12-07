#include <iostream>

#include "constants.hpp"
#include "filereader.hpp"
#include "matrix.hpp"

using namespace std;

void getPermutations(Matrix& row, Matrix& peoplePercents, Matrix& bettingOdds, int rowIndex) {
    if (rowIndex > row.getRows() - 1) {
        //row.print();
        //cout << "---------------" << endl;
    } else {
        for (int c = 0; c < row.getCols(); ++c) {
            row.set(c, rowIndex, 1.0);
            getPermutations(row, peoplePercents, bettingOdds, rowIndex + 1);
            row.set(c, rowIndex, 0.0);
        }
    }
}

int main() {
    cout << "PoolPlay starting..." << endl;

    cout << "Parsing file..." << endl;
    Matrix peoplePercents, bettingOdds;
    FileReader fr(INPUT_PATH);
    fr.parseFile(peoplePercents, bettingOdds);

    cout << "Normalizing to probabilities..." << endl;
    peoplePercents.normalize();
    bettingOdds.normalize();

    cout << "Generating permutations..." << endl;
    Matrix row(peoplePercents.getRows(), peoplePercents.getCols());
    getPermutations(row, peoplePercents, bettingOdds, 0);

    //peoplePercents.print();
    //bettingOdds.print();

    return 0;
}