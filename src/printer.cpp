#include "printer.hpp"

Printer::Printer(bool webrequest, bool info): webrequest(webrequest), info(info) {
    // nothing more
}

void Printer::print(string str) {
    if (!webrequest && !info) {
        std::cout << str << endl;
    }
}

void Printer::print(vector<string> vec) {
    if (!webrequest) {
        for (string e: vec) {
            cout << e << endl;
        }
    }
}

void Printer::print(string str, int val) {
    if (!webrequest && !info) {
        cout << str << val  << endl;
    }
}

void Printer::print(string str, double val, int pre) {
    if (!webrequest && !info) {
        cout << fixed << std::setprecision(pre) << str << val  << endl;
    }
}

void Printer::print(Matrix& m) {
    if (!webrequest) {
        m.print();
    }
}