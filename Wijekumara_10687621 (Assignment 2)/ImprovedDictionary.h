/*
 * Class: ImprovedDictionary class (ImprovedDictionary header file)
 * Description: This header file defines the ImprovedDictionary class, which extends the
 * functionality of the Dictionary class. It provides additional features such as guessing
 * a specific word and adding new words to the dictionary.
 * Inputs: The class methods accept user input for adding words and guessing.
 * Outputs: The methods provide functionality to display the menu, add words, and guess
 * a specific word.
 * Written by: Kavindu Akash
 * Date: 16/10/2024
 */

#ifndef IMPROVEDDICTIONARY_H
#define IMPROVEDDICTIONARY_H

#include "Dictionary.h"

class ImprovedDictionary : public Dictionary {
public:
    // Override the menu function
    void menu() override;

    // Function to guess the fourth word
    void guessFourthWord();

    // Function to add a word to the dictionary
    void addWord();

    // Function to load the dictionary
    void loadDictionary();
};

#endif 
