#ifndef PRINTER
#define PRINTER

#include <iostream>
#include <iomanip>
#include <vector>

#include "matrix.hpp"

using namespace std;

class Printer {
    private:
        bool webrequest, info;
    public:
        Printer(bool webrequest, bool info);
        void print(string str);
        void print(vector<string> vec);
        void print(string str, int val);
        void print(string str, double val, int pre);
        void print(Matrix& m);
};

#endif