/*
 * Class: ImprovedDictionary (ImprovedDictionary implementation file)
 * Description: This implementation file defines the ImprovedDictionary class, which extends
 * the functionality of the Dictionary class. It provides additional features such as loading
 * a dictionary, searching for words, guessing a specific word from definitions, and adding
 * new words to the dictionary.
 * Inputs: The methods accept user inputs for loading dictionaries, guessing words, and adding
 * new words to the dictionary.
 * Outputs: The methods provide functionality to display the menu, perform searches, play a
 * guessing game, and save new words to a file.
 * Written by: Kavindu Akash
 * Date: 16/10/2024
 */

#include "ImprovedDictionary.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <algorithm>
#include <fstream>
#include <limits>

 // Override the menu function
void ImprovedDictionary::menu() {
    while (true) {
        std::cout << "Menu:\n";
        std::cout << "1. Load dictionary\n";
        std::cout << "2. Search for a word\n";
        std::cout << "3. Guess the fourth word\n"; // New option
        std::cout << "4. Add a word\n";             // New option
        std::cout << "5. Exit\n";
        std::cout << "Select an option: ";

        int option;
        std::cin >> option;

        // Clear input buffer if invalid input is encountered
        if (std::cin.fail()) {
            std::cin.clear(); 
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Ignore bad input
            std::cout << "Invalid input. Please enter a number between 1 and 5.\n";
            continue; 
        }

        switch (option) {
        case 1:
            loadDictionary();
            break;
        case 2: {
            std::string userWord;
            std::cout << "Enter a word to find its type and definition: ";
            std::cin >> userWord;
            searchWord(userWord);
            break;
        }
        case 3:
            guessFourthWord(); // Call the new function
            break;
        case 4:
            addWord();         // Call the new function
            break;
        case 5:
            std::cout << "Exiting the program.\n";
            return; // Exit the menu loop
        default:
            std::cout << "Invalid option. Please try again.\n";
            break;
        }
    }
}

// Function to load the dictionary
void ImprovedDictionary::loadDictionary() {
    std::string filename;
    std::cout << "Enter file name to load (or press enter for default): ";
    std::cin.ignore(); 
    std::getline(std::cin, filename); 

    // Try to load the specified file, fallback to the default if necessary
    if (!filename.empty() && !loadFromFile(filename)) {
        std::cout << "Attempting to load default file 'dictionary_2024S1.txt'.\n";
        if (loadFromFile("dictionary_2024S1.txt")) {
            std::cout << "Default dictionary loaded successfully.\n";
        }
        else {
            std::cout << "Failed to load default dictionary file.\n";
        }
    }
    else if (filename.empty()) {
        if (loadFromFile("dictionary_2024S1.txt")) {
            std::cout << "Default dictionary loaded successfully.\n";
        }
        else {
            std::cout << "Failed to load default dictionary file.\n";
        }
    }
    else {
        std::cout << "Dictionary loaded successfully.\n";
    }
}

// Function to guess the fourth word
void ImprovedDictionary::guessFourthWord() {
    std::ifstream scoreFile("highscore.txt");
    int highScore = 0;
    if (scoreFile.is_open()) {
        scoreFile >> highScore;
        scoreFile.close();
    }

    int currentScore = 0;
    std::cout << "Welcome to 'Guess the Fourth Word'!\n";
    std::cout << "Current High Score: " << highScore << "\n";
    std::cout << "Instructions: Guess the fourth word in the definition.\n";

    std::srand(static_cast<unsigned int>(std::time(nullptr))); 

    while (true) {
        // Select a random word with more than four words in its definition
        std::vector<Word> validWords;
        for (const auto& word : words) {
            std::istringstream iss(word.getDefinition());
            std::string temp;
            int wordCount = 0;
            while (iss >> temp) {
                wordCount++;
            }
            if (wordCount > 4) {
                validWords.push_back(word);
            }
        }

        if (validWords.empty()) {
            std::cout << "No valid words found in the dictionary load the dictionary file and try again later.\n";
            break;
        }

        // Randomly select a word from the valid words
        int randomIndex = std::rand() % validWords.size();
        Word selectedWord = validWords[randomIndex];

        // Replace the fourth word in the definition with underscores
        std::istringstream definitionStream(selectedWord.getDefinition());
        std::string wordToGuess, definition, temp;
        int count = 0;

        while (definitionStream >> temp) {
            if (count == 3) { // Fourth word (0-based index)
                wordToGuess = temp;
                definition += std::string(wordToGuess.length(), '_') + " ";
            }
            else {
                definition += temp + " ";
            }
            count++;
        }

        // Game loop
        std::cout << "Definition: " << definition << "\n";
        std::cout << "Guess the fourth word: ";
        std::string playerGuess;
        std::cin.ignore(); // Clear the newline character from the previous input
        std::getline(std::cin, playerGuess);

        // Check the player's guess
        if (toLowerCase(playerGuess) == toLowerCase(wordToGuess)) {
            std::cout << "Congratulations! You guessed correctly.\n";
            currentScore += 10;
        }
        else {
            std::cout << "Incorrect! The correct word was: " << wordToGuess << "\n";
            std::cout << "Your final score: " << currentScore << "\n";
            break; // End the game on incorrect guess
        }

        // Check if the player has beaten the high score
        if (currentScore > highScore) {
            std::cout << "Congratulations! You've beaten the high score!\n";
            std::ofstream scoreFile("highscore.txt");
            if (scoreFile.is_open()) {
                scoreFile << currentScore;
                scoreFile.close();
            }
        }
    }
}

// ADD WORD FUNCTION IS IMPLEMENTED BELOW


void ImprovedDictionary::addWord() {
    std::string wordName, wordType, wordDefinition;

    std::cout << "Enter the word name: ";
    std::cin.ignore(); 
    std::getline(std::cin, wordName);

    // Convert to lowercase for comparison
    std::string lowerWordName = toLowerCase(wordName);

    // Check if the word already exists
    for (const auto& word : words) {
        if (toLowerCase(word.getName()) == lowerWordName) {
            std::cout << "Error: Word exists, elevated privileges required to edit existing words.\n";
            return; // Exit the function if the word already exists
        }
    }

    std::cout << "Enter the word type: ";
    std::getline(std::cin, wordType);

    std::cout << "Enter the word definition: ";
    std::getline(std::cin, wordDefinition);

    // Create a new Word instance and add it to the dictionary
    Word newWord(wordName, wordType, wordDefinition); 
    words.push_back(newWord);

    // Ask the user for the file name to save the dictionary
    std::string filename;
    std::cout << "Enter file name to save the dictionary (or press enter to use the default file): ";
    std::getline(std::cin, filename);

    // If no filename is provided, use the default filename
    if (filename.empty()) {
        filename = "dictionary_2024S1.txt"; // Default filename
    }

    // Save the updated dictionary to the specified file in append mode
    std::ofstream outFile(filename, std::ios::app); 
    if (outFile.is_open()) {
        outFile << "Type: " << newWord.getType() << "\n" 
            << "Definition: " << newWord.getDefinition() << "\n"
            << "Word: " << newWord.getName() << "\n\n"; 
        outFile.close();
        std::cout << "New word added and dictionary saved successfully to " << filename << ".\n";
    }
    else {
        std::cout << "Error: Could not open file for writing.\n";
    }
}
