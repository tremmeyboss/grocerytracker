// GroceryTracker.cpp
// CS210 Project Three - Corner Grocer Item-Tracking Program
// Author: Drew Trembley
//
// Description: Reads a day's purchase records from a text file, counts how
//              often each item was purchased, and lets the user query that
//              data through a simple menu. A backup of the frequency data is
//              written to frequency.dat automatically when the program starts.

#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <limits>

// ---------------------------------------------------------------------------
// GroceryTracker class
// Encapsulates the item-frequency data and the operations that act on it.
// The data (the map) is private; only the public methods can touch it.
// ---------------------------------------------------------------------------
class GroceryTracker {
private:
    std::map<std::string, int> itemFrequencies; // item name -> times purchased
    std::string inputFileName;                   // source data file

    // Reads every item from the input file and counts occurrences.
    // The stream extraction operator (>>) pulls one whitespace-delimited
    // token at a time, so this works whether items sit on separate lines
    // or are separated by spaces.
    void loadDataFromFile() {
        std::ifstream inputFile(inputFileName);
        if (!inputFile.is_open()) {
            std::cout << "Error: could not open " << inputFileName << ".\n";
            return;
        }

        std::string item;
        while (inputFile >> item) {
            itemFrequencies[item]++; // inserts the key if new, then increments
        }
        inputFile.close();
    }

public:
    // Constructor: store the file name, load the data, and write the backup.
    // This means the frequency.dat backup is created with no user action.
    GroceryTracker(const std::string& fileName) : inputFileName(fileName) {
        loadDataFromFile();
        backupDataToFile("frequency.dat");
    }

    // Data File Creation: write every item and its count to a backup file.
    void backupDataToFile(const std::string& backupFileName) const {
        std::ofstream backupFile(backupFileName);
        if (!backupFile.is_open()) {
            std::cout << "Error: could not create " << backupFileName << ".\n";
            return;
        }

        for (const auto& pair : itemFrequencies) {
            backupFile << pair.first << " " << pair.second << "\n";
        }
        backupFile.close();
    }

    // Menu Option One: return how many times a single item was purchased.
    // Returns 0 if the item never appears in the data.
    int getFrequencyOf(const std::string& item) const {
        auto it = itemFrequencies.find(item);
        if (it != itemFrequencies.end()) {
            return it->second;
        }
        return 0;
    }

    // Menu Option Two: print every item next to its numeric frequency.
    void printAllFrequencies() const {
        for (const auto& pair : itemFrequencies) {
            std::cout << pair.first << " " << pair.second << "\n";
        }
    }

    // Menu Option Three: print every item as a histogram of asterisks,
    // one asterisk per purchase.
    void printHistogram() const {
        for (const auto& pair : itemFrequencies) {
            std::cout << pair.first << " ";
            for (int i = 0; i < pair.second; i++) {
                std::cout << "*";
            }
            std::cout << "\n";
        }
    }
};

// ---------------------------------------------------------------------------
// Menu helper functions
// ---------------------------------------------------------------------------

// Prints the four menu choices.
void displayMenu() {
    std::cout << "\n========== Corner Grocer ==========\n";
    std::cout << "1. Look up the frequency of a single item\n";
    std::cout << "2. Print all item frequencies\n";
    std::cout << "3. Print item frequency histogram\n";
    std::cout << "4. Exit\n";
    std::cout << "Enter your choice (1-4): ";
}

// Reads a valid menu choice (1-4) and rejects anything else.
// Handles both non-numeric input and out-of-range numbers so a bad
// entry cannot crash the program or get stuck in a loop.
int getValidatedChoice() {
    int choice;
    while (true) {
        if (std::cin >> choice && choice >= 1 && choice <= 4) {
            return choice;
        }
        std::cout << "Invalid choice. Please enter a number from 1 to 4: ";
        std::cin.clear(); // clear the error flags set by bad input
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// ---------------------------------------------------------------------------
// main
// ---------------------------------------------------------------------------
int main() {
    // Building the tracker reads the input file and writes the frequency.dat
    // backup, all inside the constructor.
    GroceryTracker tracker("CS210_Project_Three_Input_File.txt");

    int choice = 0;
    do {
        displayMenu();
        choice = getValidatedChoice();

        switch (choice) {
            case 1: {
                std::cout << "Enter the item to look up: ";
                std::string item;
                std::cin >> item;
                std::cout << item << " was purchased "
                          << tracker.getFrequencyOf(item) << " time(s).\n";
                break;
            }
            case 2:
                std::cout << "\nItem frequencies:\n";
                tracker.printAllFrequencies();
                break;
            case 3:
                std::cout << "\nItem frequency histogram:\n";
                tracker.printHistogram();
                break;
            case 4:
                std::cout << "Exiting the program. Goodbye!\n";
                break;
        }
    } while (choice != 4);

    return 0;
}