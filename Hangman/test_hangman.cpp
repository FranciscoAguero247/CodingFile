#include "hangman_logic.h"
#include <cassert>

int main()
{
    const std::string word = "account";
    std::string revealed(word.size(), '_');

    assert(applyGuess(word, revealed, 'c'));
    assert(revealed == "_cc____");  // Both c's are revealed

    assert(!applyGuess(word, revealed, 'z'));
    assert(revealed == "_cc____");  // A wrong guess changes nothing
}