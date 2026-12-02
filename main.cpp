
#include <iostream>
#include <fstream>
#include <thread>
#include <chrono>
#include <string>
#include <ctime>
#include <limits>
#include <cctype>

using namespace std;

// Function to get the current date and time
string getCurrentTime() {
    time_t now = time(nullptr);
    if (now == static_cast<time_t>(-1)) {
        return "Unknown time";
    }

    tm localTm{};
#if defined(_MSC_VER)
    if (localtime_s(&localTm, &now) != 0) {
        return "Unknown time";
    }
#elif defined(_WIN32)
    tm* tmp = localtime(&now);
    if (tmp == nullptr) {
        return "Unknown time";
    }
    localTm = *tmp;
#else
    if (localtime_r(&now, &localTm) == nullptr) {
        return "Unknown time";
    }
#endif

    char buffer[64];
    if (strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &localTm) == 0) {
        return "Unknown time";
    }

    return string(buffer);
}

// Function to save traffic light records
void saveRecord(const string& color) {
    ofstream file("light.txt", ios::app);

    if (file.is_open()) {
        file << getCurrentTime()
             << " - Traffic Light: "
             << color << endl;

        file.close();
    } else {
        cout << "Error: Could not open light.txt" << endl;
    }
}

// Function to display traffic light
void displayLight(const string& color) {
    struct LightInfo {
        const char* name;
        const char* label;
        const char* action;
        int slot;
    };

    const LightInfo lights[] = {
        {"RED",    "[  RED   ]", "STOP!",      0},
        {"YELLOW", "[ YELLOW ]", "GET READY!", 1},
        {"GREEN",  "[ GREEN  ]", "GO!",        2}
    };

    cout << "\n============================\n";
    cout << "     TRAFFIC LIGHT SYSTEM\n";
    cout << "============================\n";

    const LightInfo* active = nullptr;
    for (const auto& light : lights) {
        if (color == light.name) {
            active = &light;
            break;
        }
    }

    for (int slot = 0; slot < 3; slot++) {
        if (active && active->slot == slot) {
            cout << "        " << active->label << "\n";
        } else {
            cout << "        [        ]\n";
        }
    }

    if (active) {
        cout << "\n" << active->action << "\n";
    }

    saveRecord(color);
}

// Function for countdown
void countdown(int seconds) {
    for (int i = seconds; i > 0; i--) {
        cout << "Time remaining: " << i
             << (i == 1 ? " second " : " seconds") << "   \r";
        cout.flush();

        this_thread::sleep_for(chrono::seconds(1));
    }

    cout << "Time remaining: 0 seconds   \n";
}

// Helper to ask yes/no safely without leaving trailing characters in cin
bool askContinue() {
    while (true) {
        cout << "Continue simulation? (y/n): ";
        string input;
        if (!getline(cin, input)) {
            return false;
        }

        // Trim leading whitespace
        size_t first = input.find_first_not_of(" \t\r\n");
        if (first == string::npos) {
            cout << "Please enter 'y' or 'n'.\n";
            continue;
        }

        char ch = static_cast<char>(tolower(static_cast<unsigned char>(input[first])));
        if (ch == 'y') {
            return true;
        }
        if (ch == 'n') {
            return false;
        }

        cout << "Invalid input. Please enter 'y' or 'n'.\n";
    }
}

// Function to run traffic light cycle
void runTrafficLight() {
    const int greenTime = 5;
    const int yellowTime = 2;
    const int redTime = 5;

    cout << "\nStarting Traffic Light Simulation...\n";

    while (true) {
        // GREEN LIGHT
        displayLight("GREEN");
        countdown(greenTime);

        // YELLOW LIGHT
        displayLight("YELLOW");
        countdown(yellowTime);

        // RED LIGHT
        displayLight("RED");
        countdown(redTime);

        cout << "\nOne traffic light cycle completed.\n";

        if (!askContinue()) {
            break;
        }
    }

    cout << "\nTraffic simulation stopped.\n";
}

// Function to show saved records
void showRecords() {
    ifstream file("light.txt");

    if (!file.is_open()) {
        cout << "\nNo traffic records found.\n";
        return;
    }

    string line;

    cout << "\n======= TRAFFIC RECORDS =======\n";

    while (getline(file, line)) {
        cout << line << endl;
    }

    file.close();
}

// Main menu
int main() {
    int choice = 0;

    do {
        cout << "\n================================\n";
        cout << "   SMART TRAFFIC LIGHT SYSTEM\n";
        cout << "================================\n";
        cout << "1. Start Traffic Simulation\n";
        cout << "2. View Traffic Records\n";
        cout << "3. Exit\n";
        cout << "================================\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            if (cin.eof()) {
                cout << "\nExiting.\n";
                break;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid input. Please enter a number (1-3).\n";
            choice = 0;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                runTrafficLight();
                break;

            case 2:
                showRecords();
                break;

            case 3:
                cout << "\nThank you for using the system!\n";
                break;

            default:
                cout << "\nInvalid choice. Please try again.\n";
        }

    } while (choice != 3);

    return 0;
}
