#pragma once
#include <string>

inline bool applyGuess(const std::string& word, std::string& revealed, char guess)
{
    bool found = false;

    for (std::size_t i = 0; i < word.size(); ++i) {
        if (word[i] == guess) {
            revealed[i] = guess;
            found = true;
        }
    }

    return found;
}