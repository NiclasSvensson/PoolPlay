#include <iostream>

#include "filereader.hpp"

int main() {
    std::cout << "PoolPLay starts..." << std::endl;
    FileReader fr("../input/input.txt");
    fr.parseFile();
    return 0;
}