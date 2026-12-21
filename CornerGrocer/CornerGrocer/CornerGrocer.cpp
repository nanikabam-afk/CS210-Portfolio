#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <limits>
using namespace std;

// This class stores grocery items and their purchase counts.
class GroceryTracker {
private:
    map<string, int> itemCounts;

public:
    // Read the grocery list and count each item.
    void loadItems() {
        ifstream inputFile("CS210_Project_Three_Input_File.txt");
        string item;

        if (!inputFile.is_open()) {
            cout << "Error: Could not open the grocery input file." << endl;
            return;
        }

        while (inputFile >> item) {
            itemCounts[item]++;
        }

        inputFile.close();
        saveBackup();
    }

    // Save the purchase counts to the required backup file.
    void saveBackup() {
        ofstream outputFile("frequency.dat");

        if (!outputFile.is_open()) {
            cout << "Error: Could not create frequency.dat." << endl;
            return;
        }

        for (const auto& entry : itemCounts) {
            outputFile << entry.first << " " << entry.second << endl;
        }

        outputFile.close();
    }

    // Menu option 1: Find how many times an item was purchased.
    void searchItem() {
        string item;
        cout << "Enter the item you want to search for: ";
        cin >> item;

        cout << item << " was purchased "
            << itemCounts[item] << " times." << endl;
    }

    // Menu option 2: Display all items and their counts.
    void printFrequencies() {
        for (const auto& entry : itemCounts) {
            cout << entry.first << " " << entry.second << endl;
        }
    }

    // Menu option 3: Display a histogram.
    void printHistogram() {
        for (const auto& entry : itemCounts) {
            cout << entry.first << " ";

            for (int i = 0; i < entry.second; i++) {
                cout << "*";
            }

            cout << endl;
        }
    }
};

int main() {
    GroceryTracker tracker;
    tracker.loadItems();

    int choice = 0;

    while (choice != 4) {
        cout << "\n===== CORNER GROCER MENU =====" << endl;
        cout << "1. Search for an item" << endl;
        cout << "2. Display item frequencies" << endl;
        cout << "3. Display histogram" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        switch (choice) {
        case 1:
            tracker.searchItem();
            break;
        case 2:
            tracker.printFrequencies();
            break;
        case 3:
            tracker.printHistogram();
            break;
        case 4:
            cout << "Thank you for using Corner Grocer!" << endl;
            break;
        default:
            cout << "Invalid choice. Please select 1 through 4." << endl;
        }
    }

    return 0;
}