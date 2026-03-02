#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <limits>
#include <iomanip>
#include <filesystem>

using namespace std;

class GroceryTracker {
private:
    map<string, int> itemFrequency;

    // Converts input to a consistent format (simple normalization)
    // This helps if the file has "Apples" and user types "apples"
    string normalizeWord(const string& word) const {
        if (word.empty()) return word;

        string result = word;
        // Make first letter uppercase and rest lowercase (basic title-case)
        for (size_t i = 0; i < result.size(); ++i) {
            result[i] = static_cast<char>(tolower(result[i]));
        }
        result[0] = static_cast<char>(toupper(result[0]));
        return result;
    }

public:
    // Load data from the input file and populate the map
    bool loadInputFile(const string& inputFileName) {
        ifstream inFile(inputFileName);
        if (!inFile.is_open()) {
            return false;
        }

        string item;
        while (inFile >> item) {
            item = normalizeWord(item);
            itemFrequency[item]++;
        }

        inFile.close();
        return true;
    }

    // Write backup data to frequency.dat (auto-created at program start)
    bool writeBackupFile(const string& outputFileName) const {
        ofstream outFile(outputFileName);
        if (!outFile.is_open()) {
            return false;
        }

        for (const auto& pair : itemFrequency) {
            outFile << pair.first << " " << pair.second << endl;
        }

        outFile.close();
        return true;
    }

    // Return the frequency of one item
    int getItemFrequency(const string& itemName) const {
        string key = normalizeWord(itemName);

        auto it = itemFrequency.find(key);
        if (it != itemFrequency.end()) {
            return it->second;
        }
        return 0;
    }

    // Print all items and numeric frequencies
    void printAllFrequencies() const {
        for (const auto& pair : itemFrequency) {
            cout << left << setw(15) << pair.first << " " << pair.second << endl;
        }
    }

    // Print histogram using '*' repeated frequency times
    void printHistogram(char symbol = '*') const {
        for (const auto& pair : itemFrequency) {
            cout << left << setw(15) << pair.first << " ";
            for (int i = 0; i < pair.second; ++i) {
                cout << symbol;
            }
            cout << endl;
        }
    }

    // Simple check for empty dataset
    bool isEmpty() const {
        return itemFrequency.empty();
    }
};

// Displays the menu
void displayMenu() {
    cout << "\n========== Corner Grocer Item Tracker ==========\n";
    cout << "1. Look up an item frequency\n";
    cout << "2. Print all item frequencies\n";
    cout << "3. Print histogram\n";
    cout << "4. Exit\n";
    cout << "Choose an option (1-4): ";
}

// Gets a validated integer choice in range
int getValidatedMenuChoice(int minChoice, int maxChoice) {
    int choice;

    while (true) {
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number (" << minChoice << "-" << maxChoice << "): ";
            continue;
        }

        if (choice < minChoice || choice > maxChoice) {
            cout << "Out of range. Please enter (" << minChoice << "-" << maxChoice << "): ";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear rest of line
        return choice;
    }
}

int main() {
    const string inputFileName = "CS210_Project_Three_Input_File.txt";
    const string backupFileName = "frequency.dat";

    GroceryTracker tracker;

    // Load input file
    if (!tracker.loadInputFile(inputFileName)) {
        cout << "ERROR: Could not open input file: " << inputFileName << endl;
        cout << "Make sure the file is in the same folder as your program (working directory).\n";
        return 1;
    }

    // Create backup file automatically at start
    if (!tracker.writeBackupFile(backupFileName)) {
        cout << "WARNING: Could not create backup file: " << backupFileName << endl;
        cout << "Program will continue, but backup may be missing.\n";
    }

    if (tracker.isEmpty()) {
        cout << "WARNING: Input file loaded, but no items were found.\n";
    }

    // Menu loop
    bool running = true;
    while (running) {
        displayMenu();
        int option = getValidatedMenuChoice(1, 4);

        if (option == 1) {
            string item;
            cout << "Enter the item you want to search for: ";
            getline(cin, item);

            int freq = tracker.getItemFrequency(item);
            cout << "Frequency of \"" << item << "\": " << freq << endl;
        }
        else if (option == 2) {
            cout << "\n--- All Item Frequencies ---\n";
            tracker.printAllFrequencies();
        }
        else if (option == 3) {
            cout << "\n--- Histogram ---\n";
            tracker.printHistogram('*');
        }
        else if (option == 4) {
            cout << "Exiting program. Goodbye!\n";
            running = false;
        }
    }

    return 0;
}