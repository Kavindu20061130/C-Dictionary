/*
 * Class: Word class
 * Description:Word struct which was in assignment one is seperated to a  seperate class name word class
 * in this.This class represents a word with its name,  type , and definition.
 * It encapsulates the details of a word and provides methods to set and retrieve these details.
 * Additionally, it includes a method to print the word's name, type, and definition.
 * Inputs: - name: The name of the word.
 *         - type: The type of the word .
 *         - definition: A explanation of the word.
 * Outputs: in this code it provides methods to retrieve and set the word's details and print the definition.
 * Written by: Kavindu Akash
 * Date: 16/10/2024
 */


#ifndef WORD_H  
#define WORD_H

#include <iostream>
#include <string>

class Word {
private:
    std::string name;
    std::string type;
    std::string definition;

public:
    // Constructor
    Word(const std::string& name = "", const std::string& type = "", const std::string& definition = "")
        : name(name), type(type), definition(definition) {}

    // Getters
    std::string getName() const { return name; }
    std::string getType() const { return type; }
    std::string getDefinition() const { return definition; }

    // Setters
    void setName(const std::string& name) { this->name = name; }
    void setType(const std::string& type) { this->type = type; }
    void setDefinition(const std::string& definition) { this->definition = definition; }

    // Print definition
    void printDefinition() const {
        std::cout << "Word name: " << name << "\n";
        std::cout << "Word type: " << type << "\n";
        std::cout << "Word definition: " << definition << "\n";
    }
};

#endif 



