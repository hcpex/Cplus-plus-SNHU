#include <iostream>
#include <fstream>
#include <limits>
#include <string>
#include <unordered_map>

const std::string INPUT_FILE_NAME = "CS210_Project_Three_Input_File.txt";
const std::string BACKUP_FILE_NAME = "frequency.dat";

class GroceryTracker {
public:
    bool loadFrequencies() {
        std::string line;
        std::ifstream f(INPUT_FILE_NAME);

        // If file is not open, print error and return false
        if (!f.is_open()) {
            std::cout << "[loadFrequencies] failed to open file" << std::endl;
            return false;
        }

        freqMap.clear();

        while (std::getline(f, line)) {
            // Trim back of string to clear \r terminator
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }

            if (!line.empty()) {
                freqMap[line]++;
            }
        }

        // Close file
        f.close();
        return true;
    }

    void writeBackupFile() const {
        std::ofstream outFile(BACKUP_FILE_NAME);

        // If backup file cannot be created, print error and return
        if (!outFile.is_open()) {
            std::cout << "[writeBackupFile] failed to create backup file" << std::endl;
            return;
        }

        for (const auto& p : freqMap) {
            outFile << p.first << " " << p.second << std::endl;
        }

        // Close file
        outFile.close();
    }

    std::size_t openAndSearch(const std::string& item) const {
        auto it = freqMap.find(item);
        if (it != freqMap.end()) {
            return it->second;
        }

        return 0;
    }

    void firstMenuOption() const {
        std::string item;
        std::size_t itemCount = 0;

        std::cout << "Enter grocery item to search for: ";
        std::cin >> item;

        itemCount = openAndSearch(item);

        std::cout << "Found item " << item << ", " << itemCount << " times" << std::endl;
    }

    void secondMenuOption() const {
        for (const auto& p : freqMap) {
            std::cout << p.first << " " << p.second << std::endl;
        }
    }

    void thirdMenuOption() const {
        for (const auto& p : freqMap) {
            std::cout << p.first << " ";
            for (std::size_t i = 0; i < p.second; i++) {
                std::cout << "*";
            }
            std::cout << std::endl;
        }
    }

private:
    std::unordered_map<std::string, std::size_t> freqMap;
};

void displayMenu() {
    std::cout << "\n===== Corner Grocer Item Tracker =====\n"
              << "1. Look up frequency of a specific item\n"
              << "2. Print frequency of all items\n"
              << "3. Print histogram of all items\n"
              << "4. Exit\n"
              << "Enter your choice (1-4): ";
}

int main(int argc, char **argv) {
    int menuOption = 0;
    GroceryTracker tracker;

    // Load input records and automatically create frequency.dat at startup
    if (!tracker.loadFrequencies()) {
        return 1;
    }
    tracker.writeBackupFile();

    while (true) {
        displayMenu();

        if (!(std::cin >> menuOption)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number 1-4." << std::endl;
            continue;
        }

        switch (menuOption) {
            case 1:
                tracker.firstMenuOption();
                break;
            case 2:
                tracker.secondMenuOption();
                break;
            case 3:
                tracker.thirdMenuOption();
                break;
            case 4:
                std::cout << "Exiting program." << std::endl;
                return 0;
            default:
                std::cout << "Invalid menu option" << std::endl;
                break;
        }
    }
}