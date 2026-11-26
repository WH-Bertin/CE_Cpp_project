#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

// Function to draw the ASCII hangman
void drawHangman(int attemptsLeft) {
    cout << "\n";
    if (attemptsLeft == 6) {
        cout << "  +---+\n  |   |\n      |\n      |\n      |\n      |\n=========\n";
    } else if (attemptsLeft == 5) {
        cout << "  +---+\n  |   |\n  O   |\n      |\n      |\n      |\n=========\n";
    } else if (attemptsLeft == 4) {
        cout << "  +---+\n  |   |\n  O   |\n  |   |\n      |\n      |\n=========\n";
    } else if (attemptsLeft == 3) {
        cout << "  +---+\n  |   |\n  O   |\n /|   |\n      |\n      |\n=========\n";
    } else if (attemptsLeft == 2) {
        cout << "  +---+\n  |   |\n  O   |\n /|\\  |\n      |\n      |\n=========\n";
    } else if (attemptsLeft == 1) {
        cout << "  +---+\n  |   |\n  O   |\n /|\\  |\n /    |\n      |\n=========\n";
    } else if (attemptsLeft == 0) {
        cout << "  +---+\n  |   |\n  O   |\n /|\\  |\n / \\  |\n      |\n=========\n";
    }
}

int main() {
    srand(time(0));

    // Word list stored in a simple array
    string words[5] = {"COMPUTER", "PROGRAM", "STUDENT", "SCIENCE", "HANGMAN"};
    
    // Pick a random word
    int randomIndex = rand() % 5;
    string wordToGuess = words[randomIndex];
    
    // Create hidden word with underscore blanks
    string currentGuess = "";
    for (int i = 0; i < wordToGuess.length(); i++) {
        currentGuess += "_";
    }

    int attemptsLeft = 6;
    
    // Simple array to keep track of guessed letters
    char guessedLetters[26];
    int guessedCount = 0;

    cout << "=============================\n";
    cout << "    WELCOME TO HANGMAN!      \n";
    cout << "=============================\n";

    while (attemptsLeft > 0 && currentGuess != wordToGuess) {
        drawHangman(attemptsLeft);

        cout << "\nWord: ";
        for (int i = 0; i < currentGuess.length(); i++) {
            cout << currentGuess[i] << " ";
        }

        cout << "\nGuessed letters: ";
        for (int i = 0; i < guessedCount; i++) {
            cout << guessedLetters[i] << " ";
        }
        cout << "\nAttempts remaining: " << attemptsLeft << "\n";

        cout << "Enter a letter: ";
        char guess;
        cin >> guess;

        // Convert lowercase input to uppercase
        if (guess >= 'a' && guess <= 'z') {
            guess = guess - 32;
        }

        // Check for duplicate guess
        bool alreadyGuessed = false;
        for (int i = 0; i < guessedCount; i++) {
            if (guessedLetters[i] == guess) {
                alreadyGuessed = true;
                break;
            }
        }

        if (alreadyGuessed) {
            cout << "You already guessed that letter!\n";
            continue;
        }

        // Add guess to history array
        guessedLetters[guessedCount] = guess;
        guessedCount++;

        // Check if letter matches any character in the target word
        bool found = false;
        for (int i = 0; i < wordToGuess.length(); i++) {
            if (wordToGuess[i] == guess) {
                currentGuess[i] = guess;
                found = true;
            }
        }

        if (found) {
            cout << "Correct!\n";
        } else {
            cout << "Wrong guess!\n";
            attemptsLeft--;
        }
    }

    // Output Game Result
    if (currentGuess == wordToGuess) {
        cout << "\nCongratulations! You won! Word was: " << wordToGuess << "\n";
    } else {
        drawHangman(0);
        cout << "\nGame Over! The word was: " << wordToGuess << "\n";
    }

    return 0;
}
