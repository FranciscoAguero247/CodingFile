#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

struct WordEntry {
    string hint;
    string word;
};


void drawGallows(int wrongGuesses) {
    string head = (wrongGuesses >= 1) ? " O " : "  ";
    string body = (wrongGuesses >= 2) ? " | " : "  ";
    string leftArm = (wrongGuesses >= 3) ? "/" : " ";
    string rightArm = (wrongGuesses >= 4) ? "\\" : " ";
    string leftLeg = (wrongGuesses >= 5) ? "/" : " ";
    string rightLeg = (wrongGuesses >= 6) ? "\\" : " ";

    cout << " -----\n";
    cout << " |   |\n";
    cout << " |   " << head << "\n";
    cout << " |  " << leftArm << body << rightArm << "\n";
    cout << " |  " << leftLeg << " " << rightLeg << "\n";
    cout << " |\n";
    cout << " |______\n"; 
}

bool loadWordBank(const string& filename, vector<WordEntry>& bank) {
    ifstream inFile(filename);
    if(!inFile) {
        return false;
    }

    string line;
    while(getline(inFile, line)) {
        if(line.empty()) continue;
    
    const size_t separatorPos = line.find('|');
    if(separatorPos == string::npos) {
        continue; // Skip lines without a separator
    }

    string clue = line.substr(0, separatorPos);
    string word = line.substr(separatorPos + 1);
    for(char& ch : word) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch))); // Convert to lowercase
    }
    if(!word.empty()) {
        bank.push_back({clue, word});
    }
}
    return !bank.empty();
}

void ensureDefaultWordFile(const string& filename, const vector<WordEntry>& defaultWords) {
    ifstream checkFile(filename);
    if (checkFile.good()) {
        return;
    }

    ofstream outFile(filename);
    if (!outFile) {
        cerr << "Error: Could not open word file for writing: " << filename << endl;
        return;
    }

    for (const WordEntry& entry : defaultWords) {
        outFile << entry.hint << "|" << entry.word << "\n";
    }
    outFile.close();
}

bool readValidateGuess(char& guess) {
    while(true) {
        cout << "Enter a letter: ";
        string input;
        if(!(cin >> input)) {
            return false; // Handle input failure
        }
        if(input.length() == 1 && isalpha(static_cast<unsigned char>(input[0]))) {
            guess = static_cast<char>(tolower(static_cast<unsigned char>(input[0])));
            return true;
        } else {
            cout << "Invalid input. Please enter a single letter." << endl;
        }
    }
}

bool applyGuess(const string& word, string& revealed, char guess) {
    bool found = false;
    for(size_t i = 0; i < word.length(); ++i) {
        if(word[i] == guess) {
            revealed[i] = guess;
            found = true;
        }
    }
    return found;
}

bool isRoundOver(const string& revealed, const string& word, int wrongGuesses, const int maxWrongGuesses) {
    if(revealed == word) {
        cout << "Congratulations! You've guessed the word: " << word << "\n";
        return true;
    } else if(wrongGuesses >= maxWrongGuesses) {
        cout << "Sorry, you've run out of guesses. The word was: " << word << "\n";
        return true;
    }
    return false;
}

bool askPlayAgain() {
    while(true) {
        cout << "Do you want to play again? (y/n): ";
        string response;
        if(!(cin >> response)) {
            return false; // Handle input failure
        }
        if(response == "y" || response == "Y") {
            return true;
        }
        if(response == "n" || response == "N") {
            return false;
        } else {
            cout << "Invalid input. Please enter 'y' or 'n'." << endl;
        }
    }
}

void playRound(const WordEntry& entry, int maxWrongGuesses) {
    const string& word = entry.word;
    string revealed(word.length(), '_');
    int wrongGuesses = 0;
    vector<char> guessedLetters;

    cout << "\nClue: " << entry.hint << "\n";

    while(!isRoundOver(revealed, word, wrongGuesses, maxWrongGuesses)) {
        drawGallows(wrongGuesses);
        cout << "Word: ";

        for(char c : revealed) {
            cout << c << " ";
        }
        cout << "\nWrong guesses: " << wrongGuesses << " / " << maxWrongGuesses << "\n";

        if(!guessedLetters.empty()) {
            cout << "Guessed so far: ";
            for(size_t i = 0; i < guessedLetters.size(); ++i) {
                if(i > 0) cout << ", ";
                cout << guessedLetters[i];
            }
            cout << "\n";
        }

        char guess = '\0';
        if(!readValidateGuess(guess)) {
            cout << "\nInput error. Exiting the game.\n";
            return;
        }

        if(find(guessedLetters.begin(), guessedLetters.end(), guess) != guessedLetters.end()) {
            cout << "You've already guessed that letter. Try again.\n";
            continue;
        }
        guessedLetters.push_back(guess);

        if(applyGuess(word, revealed, guess)) {
            cout << "Nice, " << guess << " is in the word!\n";
        } else {
            cout << "Nope, " << guess << " is not in the word.\n";
            ++wrongGuesses;
        }
    }
}

int main()
{
    const string wordFile = "Word Spelling.txt";
    const int maxWrongGuesses = 6;

    const vector<WordEntry> fallbackWords = {
        {"Something that holds money in a safe place", "account"},
        {"A record of money moving in and out", "ledger"},
        {"A planned limit on spending", "budget"},
        {"A digital key used to verify identity", "token"}
    };

    ensureDefaultWordFile(wordFile, fallbackWords);

    vector<WordEntry> wordBank;
    if(!loadWordBank(wordFile, wordBank)) {
        cerr << "Warning: could not read \"" << wordFile << "\". Using built-in word list.\n";
        wordBank = fallbackWords;
    }

    srand(static_cast<unsigned int>(time(nullptr)));

    do {
        const size_t idx = static_cast<size_t>(rand()) % wordBank.size();
        playRound(wordBank[idx], maxWrongGuesses);
    } while(askPlayAgain());

    cout << "Thanks for playing Hangman!" << endl;

    return 0;
}
