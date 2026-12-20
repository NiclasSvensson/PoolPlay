#include "matrix.hpp"

// Constructor
Matrix::Matrix() : rows(0), cols(0) {
    matrix = vector<double>(0);
}

// Constructor
Matrix::Matrix(int rows, int cols, double val) : rows(rows), cols(cols) {
    matrix = vector<double>(rows*cols, val);
}

// Getter
double Matrix::get(int x, int y) const {
    return matrix[y*cols + x];
}

// Setter
void Matrix::set(int x, int y, double val) {
    matrix[y*cols + x] = val;
}

// Get the number of rows
int Matrix::getRows() const {
    return rows;
}

// Get the number of columns
int Matrix::getCols() const {
    return cols;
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
        } else if (iT == INTEGER) {
            // do nothing
        } else if (iT == DECIMAL_POINT) {
            // do nothing
        } else if (iT == BOOLEAN) {
            // do nothing
        }
        matrix[i] = stod(data[i]);
    }
}

// Normalizes matrix to propabilities
void Matrix::normalize(InputType iT) {
    for (int y = 0; y < rows; ++y) {
        double sum = 0;
        for (int x = 0; x < cols; ++x) {
            if (iT == PERCENTS) {
                sum += get(x, y);
            } else if (iT == DECIMAL) {
                set(x, y, 1 / get(x, y));
                sum += get(x, y);
            }
        }
        for (int x = 0; x < cols; ++x) {
            set(x, y, get(x, y) / sum);
        }
    }
}

// Calculate probability
double Matrix::calculateProbability(Matrix probabilities) const {
    double rowProbability = 1.0;
    for (int y = 0; y < rows; ++y) {
        double gameProbability = 0.0;
        for (int x = 0; x < cols; ++x) {
            gameProbability += get(x, y) * probabilities.get(x, y);
        }
        rowProbability *= gameProbability;
    }
    return rowProbability;
}

// Write matrix to terminal prompt
void Matrix::print() const {
    for (int y = 0; y < rows; ++y) {
        for (int x = 0; x < cols; ++x) {
            cout << setw(6) << fixed << setprecision(2) << get(x, y) << " ";
        }
        cout << endl;
    }
}