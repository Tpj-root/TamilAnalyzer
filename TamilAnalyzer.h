#ifndef TAMIL_ANALYZER_H
#define TAMIL_ANALYZER_H

#include <vector>
#include <string>
#include <unordered_map>

class TamilAnalyzer {
private:
    std::vector<std::string> letters;
    std::unordered_map<std::string, int> indexMap;
    std::vector<int> counts;

public:
    TamilAnalyzer();
    void loadLetters();
    void processFile(const std::string& filename);
    void showResults();
};

#endif