#include "TamilAnalyzer.h"
#include <iostream>
#include <fstream>
#include <thread>
#include <chrono>

TamilAnalyzer::TamilAnalyzer() {
    loadLetters();
}

void TamilAnalyzer::loadLetters() {

    // --- Add Tamil letters here ---
    // (Add full 246 later)
    std::vector<std::string> baseLetters = {
        "அ","ஆ","இ","ஈ","உ","ஊ",
        "எ","ஏ","ஐ","ஒ","ஓ","ஔ",
        "க","ங","ச","ஞ","ட","ண",
        "த","ந","ப","ம","ய","ர",
        "ல","வ","ழ","ள","ற","ன",
        "ஜ","ஷ","ஸ","ஹ","க்ஷ"
    };

    letters = baseLetters;

    counts.resize(letters.size(), 0);

    for (size_t i = 0; i < letters.size(); ++i) {
        indexMap[letters[i]] = i;
    }
}

void TamilAnalyzer::processFile(const std::string& filename) {

    std::ifstream file(filename);
    if (!file) {
        std::cerr << "File not found\n";
        return;
    }

    std::string line;

    while (std::getline(file, line)) {

        for (size_t i = 0; i < line.size(); ) {

            unsigned char c = line[i];

            std::string character;

            // UTF-8 decoding
            if (c < 128) {
                character = line.substr(i, 1);
                i += 1;
            }
            else if ((c >> 5) == 0x6) {
                character = line.substr(i, 2);
                i += 2;
            }
            else if ((c >> 4) == 0xE) {
                character = line.substr(i, 3);
                i += 3;
            }
            else if ((c >> 3) == 0x1E) {
                character = line.substr(i, 4);
                i += 4;
            }
            else {
                i++;
                continue;
            }

            if (indexMap.find(character) != indexMap.end()) {
                counts[indexMap[character]]++;

                // Animation
                std::cout << "\rProcessing: " << character << "   ";
                std::cout.flush();
                std::this_thread::sleep_for(std::chrono::milliseconds(20));
            }
        }
    }

    std::cout << "\nProcessing complete.\n";
}

void TamilAnalyzer::showResults() {

    std::cout << "\n--- Letter Frequency ---\n";

    for (size_t i = 0; i < letters.size(); ++i) {
        if (counts[i] > 0)
            std::cout << letters[i] << " : " << counts[i] << "\n";
    }
}