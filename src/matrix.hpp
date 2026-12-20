#ifndef MATRIX
#define MATRIX

#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <algorithm>

#include "constants.hpp"

using namespace std;

class Matrix {
    private:
        vector<double> matrix;
        int rows, cols;
    public:
        Matrix();
        Matrix(int r, int c, double val = 0);
        void readMatrix();
        double get(int x, int y) const;
        void set(int x, int y, double val);
        int getRows() const;
        int getCols() const;
        void load(int r, int c, vector<string>& data, InputType iT);
        void normalize(InputType iT);
        double calculateProbability(Matrix probabilities) const;
        void print() const;
};

#endif