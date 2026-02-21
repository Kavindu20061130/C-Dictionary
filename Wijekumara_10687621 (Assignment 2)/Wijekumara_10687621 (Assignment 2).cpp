/*
* File: main.cpp
* Description: This is the entry point of the dictionary application, which initializes an instance
*              of the ImprovedDictionary class. The program interacts with the user through a menu system
*              that allows them to search for words, add new words, and play a word-guessing game.
* Inputs: No direct inputs to this file, but the program takes user input through the menu once executed.
* Outputs: The program outputs menu options and results from the dictionary operations like searches,
*          word guessing game results, and confirmation of newly added words.
* Written by: Kavindu Akash
* Date: 16/10/2024
*/

#include <iostream>
#include "ImprovedDictionary.h"

int main() {
    ImprovedDictionary dictionary; 
    dictionary.menu(); // Start the menu for user interaction
    return 0;
}

