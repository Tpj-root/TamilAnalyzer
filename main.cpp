#include "TamilAnalyzer.h"
#include <iostream>

int main(int argc, char* argv[]) {

    if (argc < 2) {
        std::cout << "Usage: ./analyzer input.txt\n";
        return 0;
    }

    TamilAnalyzer analyzer;

    analyzer.processFile(argv[1]);
    analyzer.showResults();

    return 0;
}