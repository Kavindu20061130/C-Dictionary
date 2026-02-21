/*
 * Class: Dictionary class (Dictionary implementation file)
 * Description: This implementation file contains the member functions of the Dictionary class,
 * including loading a dictionary file, searching for a word, and displaying a menu for user
 * interaction.
 * Inputs: Methods accept file names and word strings as input from the user.
 * Outputs: The methods provide success or error messages based on the operations performed.
 * Written by: Kavindu Akash
 * Date: 16/10/2024
 */

#include "Dictionary.h"
#include <iostream> 
#include <fstream>  

 // Load the dictionary from a file
bool Dictionary::loadFromFile(const std::string& filename) {
    std::ifstream dictionaryReader(filename);
    if (!dictionaryReader.is_open()) {
        std::cout << "File not found: " << filename << "\n";
        return false; 
    }

    std::string buffer;
    Word currentWord;

    while (getline(dictionaryReader, buffer)) {
        if (!buffer.empty()) {
            if (buffer.find("Type: ") == 0) {
                currentWord.setType(buffer.substr(6)); 
            }
            else if (buffer.find("Definition: ") == 0) {
                currentWord.setDefinition(buffer.substr(12)); 
            }
            else if (buffer.find("Word: ") == 0) {
                currentWord.setName(buffer.substr(6)); 
            }
        }
        else {
            words.push_back(currentWord);
            currentWord = Word(); 
        }
    }

    dictionaryReader.close();
    return true; 
}

// Search for a word
void Dictionary::searchWord(const std::string& word) const {
    std::string lowerWord = toLowerCase(word);
    for (const Word& currentWord : words) {
        if (toLowerCase(currentWord.getName()) == lowerWord) {
            currentWord.printDefinition();
            return; // Exit after finding the word
        }
    }
    std::cout << "Word not found!.Please check wether you load the dictionay(option 1).\n";
}

// Display the menu and execute tasks
void Dictionary::menu() {
    while (true) {
        std::cout << "Menu:\n";
        std::cout << "1. Load dictionary\n";
        std::cout << "2. Search for a word\n";
        std::cout << "3. Exit\n";
        std::cout << "Select an option: ";

        int option;
        std::cin >> option;

        switch (option) {
        case 1: {
            std::string filename;
            std::cout << "Enter file name to load (or press enter for default): ";
            std::cin.ignore(); // Clear the newline from the buffer
            std::getline(std::cin, filename); // Use getline to allow spaces

            
            if (!filename.empty() && !loadFromFile(filename)) {
                std::cout << "Attempting to load default file 'dictionary_2024S1.txt'.\n";
                loadFromFile("dictionary_2024S1.txt"); 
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
            break;
        }
        case 2: {
            std::string userWord;
            std::cout << "Enter a word to find its type and definition: ";
            std::cin >> userWord;
            searchWord(userWord);
            break;
        }
        case 3:
            std::cout << "Exiting the program.\n";
            return; // Exit the menu loop
        default:
            std::cout << "Invalid option. Please try again.\n";
            break;
        }
    }
}

//function to convert string to lowercase
std::string Dictionary::toLowerCase(const std::string& str) const {
    std::string lowerStr = str;
    for (char& c : lowerStr) {
        c = tolower(c);
    }
    return lowerStr;
}

