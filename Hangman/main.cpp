#include <iostream>
#include <fstream>
#include <string>

using namespace std;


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


int main()
{
    ofstream outfile;
    outfile.open("Word Spelling.txt");

    outfile << "account";
    outfile.close();
    
    string word;

    ifstream inFile("Word Spelling.txt");
    getline(inFile, word);
    inFile.close();

    if(word.empty()) {
        cerr << "Error: The file is empty." << endl;
        return 1;
    }
    
    string revealed(word.length(), '_');
    const int maxWrongGuesses = 6;
    int wrongGuesses = 0;

    cout << "I am thinking of thing that holds money in a safe place\nWhat thing am I thinking?\n";

    while(wrongGuesses < maxWrongGuesses && revealed != word) {
        drawGallows(wrongGuesses);

        cout << "Word: ";
        for(char c : revealed) {
            cout << c << " ";
        }
        cout << "\nGuesses left: " << (maxWrongGuesses - wrongGuesses) << "\n";
        cout << "Enter a letter: ";

        char guess;
        if(!(cin >> guess)) {
            cerr << "Error: Invalid input. Please enter a single letter." << endl;
            cin.clear(); // Clear the error flag
            cin.ignore(10000, '\n'); // Discard invalid input
            continue; // Prompt for input again
        }

        bool correctGuess = false;
        for(size_t i = 0; i < word.length(); ++i) {
            if(word[i] == guess) {
                revealed[i] = guess;
                correctGuess = true;
            }
        }
        if(correctGuess) {
            cout << "Good guess!\n";
        } else {
            cout << "Wrong guess!\n";
        }
    }

    drawGallows(wrongGuesses);
    if(revealed == word) {
        cout << "Congratulations! You've guessed the word: " << word << "\n";
    } else {
        cout << "Sorry, you've run out of guesses. The word was: " << word << "\n";
    }
    return 0;
}
