/*
 * Class: Dictionary class (Dictionary header file)
 * Description:in this header file in dictionary class is used to represent a dictionary that holds Word objects 
 * and provides functionalities for loading a dictionary file and searching for words.
 * Inputs:The class methods accept word class and word strings as input.
 * Outputs:The class provides methods to load words from a file, search for words,
 * and print the definitions of the found words.
 * Written by: Kavindu Akash
 * Date: 16/10/2024
 */



#ifndef DICTIONARY_H
#define DICTIONARY_H

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include "Word.h"

class Dictionary {
protected:  // Changed to protected to allow access in derived classes
    std::vector<Word> words;

public:
    // Load the dictionary from a file
    bool loadFromFile(const std::string& filename);

    // Search for a word
    void searchWord(const std::string& word) const;

    // Display the menu and execute tasks
    virtual void menu();  // Marked as virtual to enable overriding

    // Helper function to convert string to lowercase
    std::string toLowerCase(const std::string& str) const;

    // Function to get the words (0ptional)
    const std::vector<Word>& getWords() const { return words; }
};

#endif 
