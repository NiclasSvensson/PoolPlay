#include <iostream>
#include <queue>

#include "constants.hpp"
#include "filereader.hpp"
#include "filewriter.hpp"
#include "matrix.hpp"

using namespace std;

void getPermutations(
    Matrix& row,
    Matrix& peoplePercents,
    Matrix& bettingOdds,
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
    priority_queue<RowProperties, vector<RowProperties>, CompareRows> pq;
    Matrix row(peoplePercents.getRows(), peoplePercents.getCols());
    getPermutations(row, peoplePercents, bettingOdds, 0, pq);

    cout << "Writing to file..." << endl;
    FileWriter fw(OUTPUT_PATH);
    fw.writeToFile(pq);

    return 0;
}