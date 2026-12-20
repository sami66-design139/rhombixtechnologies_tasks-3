// Number Guessing Game
// Build: g++ -std=c++17 -O2 guess.cpp -o guess
#include <iostream>
#include <random>
#include <limits>
#include <string>

int readInt(const std::string& prompt) {
    int x;
    while (true) {
        std::cout << prompt;
        if (std::cin >> x) return x;
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a valid number.\n";
    }
}

int main() {
    std::mt19937 rng{std::random_device{}()};
    std::cout << "=== Number Guessing Game ===\n"
                 "1) Easy   (1-50,   10 tries)\n"
                 "2) Medium (1-100,  7 tries)\n"
                 "3) Hard   (1-1000, 10 tries)\n";

    char again = 'y';
    while (again == 'y' || again == 'Y') {
        int level = 0;
        while (level < 1 || level > 3) level = readInt("Choose level (1-3): ");
        const int maxN[]   = {0, 50, 100, 1000};
        const int tries[]  = {0, 10, 7, 10};
        int hi = maxN[level], maxTries = tries[level];

        int secret = std::uniform_int_distribution<int>(1, hi)(rng);
        std::cout << "\nI'm thinking of a number between 1 and " << hi
                  << ". You have " << maxTries << " tries.\n";

        bool won = false;
        for (int attempt = 1; attempt <= maxTries; ++attempt) {
            int g = readInt("Guess #" + std::to_string(attempt) + ": ");
            if (g < 1 || g > hi) {
                std::cout << "Out of range! Stay within 1-" << hi << ".\n";
                --attempt;               // don't waste a try
                continue;
            }
            if (g == secret) {
                std::cout << "Correct! You got it in " << attempt << " tries.\n";
                won = true;
                break;
            }
            std::cout << (g > secret ? "Too high!" : "Too low!")
                      << " (" << maxTries - attempt << " left)\n";
        }
        if (!won) std::cout << "Out of tries. The number was " << secret << ".\n";

        std::cout << "\nPlay again? (y/n): ";
        std::cin >> again;
    }
    std::cout << "Thanks for playing!\n";
}
