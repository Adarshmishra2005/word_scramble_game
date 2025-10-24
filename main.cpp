#include <iostream>
#include <vector>
#include <string>
#include <algorithm>    // for shuffle
#include <random>       // for mt19937 and uniform_int_distribution
#include <ctime>        // for time()

using namespace std;

// List of words to pick from
vector<string> word_list = {
    "python", "developer", "programming", "algorithm", "function",
    "variable", "debugging", "compiler", "codechef", "machine",
    "bitcoin", "operation"
};

// Function to scramble a word
string scramble_word(string word, mt19937& rng) {
    shuffle(word.begin(), word.end(), rng);  // Shuffle using passed RNG
    return word;
}

// Main game function
void play_game(mt19937& rng) {
    // Step 1: Create a distribution to select random index from word_list
    uniform_int_distribution<int> dist(0, word_list.size() - 1);

    // Step 2: Get a random word from the list
    int index = dist(rng);
    string original_word = word_list[index];

    // Step 3: Scramble the selected word using the same RNG
    string scrambled = scramble_word(original_word, rng);

    // Step 4: Game Loop
    cout << "\n🔤 Welcome to the Word Scramble Game!\n";
    cout << "Scrambled word: " << scrambled << endl;

    int attempts = 3;
    string guess;
    while (attempts--) {
        cout << "Guess the word (or type 'exit' to quit): ";
        cin >> guess;

        if (guess == "exit") break;

        if (guess == original_word) {
            cout << "✅ Correct! You guessed it!" << endl;
            return;
        } else {
            cout << "❌ Wrong guess. Attempts left: " << attempts << endl;
        }
    }

    cout << "The correct word was: " << original_word << "\n";
}

int main() {
    // Seed RNG once at the beginning
    mt19937 rng(static_cast<unsigned int>(time(0)));

    // Game loop
    while (true) {
        play_game(rng);

        string play_again;
        cout << "Do you want to play again? (yes/no): ";
        cin >> play_again;

        if (play_again != "yes") {
            cout << "👋 Thanks for playing! Goodbye!" << endl;
            break;
        }
    }

    return 0;
}

/*
 🔤 Welcome to the Word Scramble Game!
 Scrambled word: htpyno
 Guess the word: python
 Correct!
 The correct word was: python

 Do you want to play again? (yes/no): yes
 🔤 Welcome to the Word Scramble Game!
 Scrambled word: ngimarmgrop
 Guess the word: programming
 Wrong guess. Attempts left: 2
 ...
if(no)
 then break out from while(tue)loop;*/

