#include "ItemTracker.h"

#include <fstream>
#include <cctype>
#include <algorithm>

using namespace std;

bool ItemTracker::LoadFromFile(const string& inputFileName) {
    ifstream inFile(inputFileName);

    // If the file can’t be opened, I return false so main can handle the error message.
    if (!inFile.is_open()) {
        return false;
    }

    // Clear any old data just in case this gets called more than once.
    m_frequencies.clear();

    // The input file is basically one word per line, so >> works fine here.
    string word;
    while (inFile >> word) {
        string key = Normalize(word);

        // Just being safe: ignore blank keys (shouldn’t happen with >>, but still).
        if (!key.empty()) {
            // Using map[] is convenient because if the key doesn’t exist, it creates it with 0.
            m_frequencies[key] += 1;
        }
    }

    return true;
}

bool ItemTracker::WriteBackupFile(const string& outputFileName) const {
    ofstream outFile(outputFileName);

    // If something goes wrong creating the file, return false.
    if (!outFile.is_open()) {
        return false;
    }

    // Write every item and its count. map naturally prints keys in alphabetical order.
    for (const auto& pair : m_frequencies) {
        outFile << pair.first << " " << pair.second << "\n";
    }

    // (It’s okay to rely on destructor closing too, but I like being explicit.)
    outFile.close();
    return true;
}

int ItemTracker::GetFrequency(const string& itemName) const {
    string key = Normalize(itemName);

    // find() is nice because it doesn’t accidentally create new keys like map[] can.
    auto it = m_frequencies.find(key);
    if (it == m_frequencies.end()) {
        return 0;
    }
    return it->second;
}

void ItemTracker::PrintAllFrequencies(ostream& out) const {
    for (const auto& pair : m_frequencies) {
        out << pair.first << " " << pair.second << "\n";
    }
}

void ItemTracker::PrintHistogram(ostream& out, char symbol) const {
    for (const auto& pair : m_frequencies) {
        out << pair.first << " ";

        // Print as many symbols as the frequency count.
        for (int i = 0; i < pair.second; ++i) {
            out << symbol;
        }
        out << "\n";
    }
}

string ItemTracker::Normalize(const string& text) const {
    // I normalize strings so "Apples" and "apples" count as the same item.
    return ToLower(Trim(text));
}

string ItemTracker::Trim(const string& text) {
    // Removes leading and trailing whitespace (helps with user input mostly).
    size_t start = 0;
    while (start < text.size() && isspace(static_cast<unsigned char>(text[start]))) {
        ++start;
    }

    if (start == text.size()) {
        return "";
    }

    size_t end = text.size() - 1;
    while (end > start && isspace(static_cast<unsigned char>(text[end]))) {
        --end;
    }

    return text.substr(start, end - start + 1);
}

string ItemTracker::ToLower(const string& text) {
    string result = text;
    transform(result.begin(), result.end(), result.begin(),
        [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return result;
}