#include <iostream>
#include <string>
#include <filesystem>
#include "ItemTracker.h"

using namespace std;

// I made this helper so the menu doesn’t break if someone types letters, blanks, etc.
static int ReadMenuChoice() {
    while (true) {
        cout << "\n==============================\n";
        cout << "   CORNER GROCER - MAIN MENU\n";
        cout << "==============================\n";
        cout << "1) Look up an item frequency\n";
        cout << "2) Print all item frequencies\n";
        cout << "3) Print histogram\n";
        cout << "4) Exit\n";
        cout << "Choose an option (1-4): ";

        string line;
        getline(cin, line);

        // stoi() converts a string to an int, but it can throw if the input isn't a number
        try {
            int choice = stoi(line);
            if (choice >= 1 && choice <= 4) {
                return choice;
            }
        }
        catch (...) {
            // If conversion fails, I just treat it as invalid input and re-prompt
        }

        cout << "  Invalid input. Please enter 1, 2, 3, or 4.\n";
    }
}

int main() {
    // The project directions specify this exact input file name
    const string kInputFile = "CS210_Project_Three_Input_File.txt";

    // The backup output file name required by the rubric
    const string kBackupFile = "frequency.dat";

    ItemTracker tracker;

    cout << "Working directory: " << std::filesystem::current_path() << endl;
    cout << "Looking for: " << kInputFile << endl;
    cout << "Exists here? " << std::filesystem::exists(kInputFile) << endl;

    // Step 1: Load input file and build frequency map
    if (!tracker.LoadFromFile(kInputFile)) {
        cout << "ERROR: Could not open \"" << kInputFile << "\".\n";
        cout << "Make sure the file is in the same folder as your executable.\n";
        return 1; // Exit with an error code
    }

    // Step 2: Create the backup file right away (no user intervention)
    if (!tracker.WriteBackupFile(kBackupFile)) {
        cout << "WARNING: Could not create \"" << kBackupFile << "\".\n";
        cout << "The program will still run, but the backup file won't be saved.\n";
    }

    // Step 3: Menu loop keeps running until user chooses Exit
    while (true) {
        int choice = ReadMenuChoice();

        if (choice == 1) {
            cout << "\nEnter the item you want to look for: ";
            string item;
            getline(cin, item);

            int freq = tracker.GetFrequency(item);

            // I show the normalized version so it’s clear what the program is matching
            cout << "Frequency for \"" << tracker.Normalize(item) << "\": " << freq << "\n";
        }
        else if (choice == 2) {
            cout << "\nITEM FREQUENCIES\n";
            cout << "----------------\n";
            tracker.PrintAllFrequencies(cout);
        }
        else if (choice == 3) {
            cout << "\nHISTOGRAM\n";
            cout << "---------\n";
            tracker.PrintHistogram(cout, '*');
        }
        else { // choice == 4
            cout << "\nGoodbye!\n";
            break;
        }
    }

    return 0;
}