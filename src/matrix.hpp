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
        double get(int x, int y);
        void load(int r, int c, vector<string>& data, InputType iT);
        void print();
};

#endif