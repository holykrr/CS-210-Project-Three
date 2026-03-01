#ifndef ITEMTRACKER_H
#define ITEMTRACKER_H

#include <map>
#include <string>
#include <iostream>

/*
    ItemTracker
    -----------
    I used this class to keep all of the “counting logic” in one place.
    That way main.cpp is mostly just the menu and printing output.

    I used std::map because it’s literally made to map keys -> values
    (item name -> frequency), and it also keeps the keys sorted.
*/
class ItemTracker {
public:
    // Reads the input text file and builds the frequency map.
    bool LoadFromFile(const std::string& inputFileName);

    // Writes the "item count" results to a backup file (frequency.dat).
    bool WriteBackupFile(const std::string& outputFileName) const;

    // Returns the frequency for one item (0 if it doesn't exist).
    int GetFrequency(const std::string& itemName) const;

    // Prints the full list of "item count" to the given output stream.
    void PrintAllFrequencies(std::ostream& out) const;

    // Prints a text-based histogram with a symbol (like '*') repeated for the count.
    void PrintHistogram(std::ostream& out, char symbol) const;

    // I made this public so main can show the exact item key being searched.
    std::string Normalize(const std::string& text) const;

private:
    // Private data storage: key = item name, value = number of times purchased
    std::map<std::string, int> m_frequencies;

    // Helper functions (private because main doesn’t need to call them)
    static std::string Trim(const std::string& text);
    static std::string ToLower(const std::string& text);
};

#endif
