#include "matrix.hpp"

// Constructors
Matrix::Matrix() {
    matrix = vector<double>(0, 0);
}

// Getter
double Matrix::get(int x, int y){
    return matrix[y*rows + x];
}

// Load the content of data into matrix
void Matrix::load(int r, int c, vector<string>& data, InputType iT) {
    rows = r; cols = c;
    matrix.resize(rows * cols, 0);
    for (int i = 0; i < matrix.size(); ++i) {
        if (iT == PERCENTS) {
            data[i].pop_back();
        } else if (iT == DECIMAL) {
            replace(data[i].begin(), data[i].end(), ',', '.');
        }
        matrix[i] = std::stod(data[i]);
    }
}

// Write matrix to terminal prompt
void Matrix::print() {
    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < cols; ++y) {
            std::cout << std::setw(6) << std::fixed << std::setprecision(2) << get(x, y) << " ";
        }
        std::cout << std::endl;
    }
}