/**
 * JMJ
 *
 * HighScoreMaker.cpp
 * ------------------
 *
 * Generates a binary file named HighScore.bin inside the game's
 * resource directory (`res/Score/`) containing a list of predefined
 * high-score entries (name + score).
 *
 * Responsibilities:
 * - Creates 5 static high-score entries and writes them to a binary file.
 * - Ensures the file is created with null-terminated names.
 * - Reads the file back and prints the entries to verify correctness.
 *
 * Notes:
 * - The program is primarily used as a build-time tool invoked by CMake.
 * - The relative path "../res/Score/HighScore.bin" assumes execution
 *   from the CMake build directory (e.g. `out/build`).
 */

#include <iostream>
#include <fstream>
#include <cstring>

struct HighScoreEntry {
    char name[16];
    int score;
};

int main() {
    // -- WRITE --
    std::ofstream file("res/Score/HighScore.bin", std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "The file could not be opened for writing!" << std::endl;
        return 1;
    }

    HighScoreEntry entries[5];

    std::strncpy(entries[0].name, "Poxi", sizeof(entries[0].name));
    entries[0].score = 500000;

    std::strncpy(entries[1].name, "Lotar", sizeof(entries[1].name));
    entries[1].score = 250000;

    std::strncpy(entries[2].name, "Gismo", sizeof(entries[2].name));
    entries[2].score = 100000;

    std::strncpy(entries[3].name, "Fleki", sizeof(entries[3].name));
    entries[3].score = 50000;

    std::strncpy(entries[4].name, "Hubert", sizeof(entries[4].name));
    entries[4].score = 25000;

    for (auto& e : entries)
        e.name[sizeof(e.name) - 1] = '\0';

    file.write(reinterpret_cast<char*>(entries), sizeof(entries));
    file.close();

    std::cout << "HighScore.bin successfully created!" << std::endl;


    // -- READ --
    std::ifstream file2("res/Score/HighScore.bin", std::ios::binary);
    if (!file2.is_open()) {
        std::cerr << "The file could not be opened for reading!" << std::endl;
        return 1;
    }

    HighScoreEntry readEntries[5];
    file2.read(reinterpret_cast<char*>(readEntries), sizeof(readEntries));
    file2.close();

    std::cout << "\n--- Results ---\n";
    for (int i = 0; i < 5; ++i) {
        std::cout << i + 1 << ". " << readEntries[i].name
                  << " - " << readEntries[i].score << std::endl;
    }

    return 0;
}