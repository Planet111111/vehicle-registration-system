#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <cctype>

using namespace std;

// Base class representing a general User
class User {
private:
    string name;
    string email;
    string phone;

public:
    // Default constructor
    User() : name(""), email(""), phone("") {}

    // Parameterized constructor
    User(string name, string email, string phone) : name(name), email(email), phone(phone) {}

    // Getters and Setters for encapsulation
    string getName() const { return name; }
    void setName(const string& n) { name = n; }

    string getEmail() const { return email; }
    void setEmail(const string& e) { email = e; }

    string getPhone() const { return phone; }
    void setPhone(const string& p) { phone = p; }
};

// Derived class demonstrating Inheritance and Constructor Chaining
class VehicleOwner : public User {
public:
    // Default constructor chaining
    VehicleOwner() : User() {}

    // Constructor chaining to base class
    VehicleOwner(string name, string email, string phone) : User(name, email, phone) {}
};

// Associated Vehicle class forming a relationship with VehicleOwner
class Vehicle {
private:
    string plateNumber;
    string vehicleType;
    int year;
    VehicleOwner owner; // Composition/Association relationship

public:
    // Default constructor
    Vehicle() : plateNumber(""), vehicleType(""), year(0), owner() {}

    // Parameterized constructor
    Vehicle(string plate, string type, int y, VehicleOwner o) 
        : plateNumber(plate), vehicleType(type), year(y), owner(o) {}

    // Getters and Setters
    string getPlateNumber() const { return plateNumber; }
    void setPlateNumber(const string& p) { plateNumber = p; }

    string getVehicleType() const { return vehicleType; }
    void setVehicleType(const string& t) { vehicleType = t; }

    int getYear() const { return year; }
    void setYear(int y) { year = y; }

    VehicleOwner getOwner() const { return owner; }
    void setOwner(const VehicleOwner& o) { owner = o; }
};

// --- Input Validation Functions ---

bool validateEmail(const string& email) {
    if (email.empty()) return false;
    
    size_t atPos = email.find('@');
    size_t dotPos = email.find('.', atPos); // Dot should ideally come after @
    
    if (atPos == string::npos || dotPos == string::npos) return false;
    
    // Must not start or end with invalid delimiter characters
    if (email.front() == '@' || email.front() == '.' || email.back() == '@' || email.back() == '.') {
        return false;
    }
    return true;
}

bool validatePhone(const string& phone) {
    // Must begin with +250 and be exactly 13 characters long
    if (phone.length() != 13 || phone.rfind("+250", 0) != 0) {
        return false;
    }
    // Must contain only digits after the country code
    for (size_t i = 4; i < phone.length(); ++i) {
        if (!isdigit(phone[i])) return false;
    }
    return true;
}

bool validatePlate(const string& plate) {
    if (plate.length() < 5 || plate.length() > 8) return false;
    
    // Plate number must consist of letters and digits only
    for (char c : plate) {
        if (!isalnum(c)) return false;
    }
    return true;
}

// --- System Core Functionality ---

void addRecord() {
    ofstream outFile("records.txt", ios::app); // Append mode
    if (!outFile) {
        cout << "\nError opening file for writing!\n";
        return;
    }

    string plate, type, name, email, phone;
    string yearStr;
    int year = 0;

    cout << "\n--- Register New Vehicle & Owner ---\n";
    
    cin.ignore();
    while (true) {
        cout << "Enter Plate Number (e.g., RAA123A): ";
        getline(cin, plate);
        if (validatePlate(plate)) break;
        cout << "Invalid plate format! Please try again.\n";
    }

    cout << "Enter Vehicle Type (e.g., Sedan, SUV): ";
    getline(cin, type);

    while (true) {
        cout << "Enter Manufacture Year: ";
        getline(cin, yearStr);
        stringstream ss(yearStr);
        if (ss >> year && year > 1800 && year <= 2026) break;
        cout << "Invalid year! Please enter a valid number.\n";
    }

    cout << "Enter Owner Full Name: ";
    getline(cin, name);

    while (true) {
        cout << "Enter Owner Email Address: ";
        getline(cin, email);
        if (validateEmail(email)) break;
        cout << "Invalid email! (Must contain '@' and '.' and be structurally sound).\n";
    }

    while (true) {
        cout << "Enter Owner Phone Number (e.g., +250788123456): ";
        getline(cin, phone);
        if (validatePhone(phone)) break;
        cout << "Invalid phone number! (Must start with +250 and be 13 characters long).\n";
    }

    // Write to records.txt in CSV format
    outFile << plate << "," << type << "," << year << "," << name << "," << email << "," << phone << "\n";
    outFile.close();
    
    cout << "\nRecord successfully saved to records.txt!\n";
}

void displayAllRecords() {
    ifstream inFile("records.txt");
    if (!inFile) {
        cout << "\nNo records found. Please add a record first!\n";
        return;
    }

    string line;
    
    // Print Table Headers
    cout << "\n" << string(105, '-') << "\n";
    cout << left << setw(12) << "Plate No" 
         << setw(14) << "Vehicle Type" 
         << setw(8)  << "Year" 
         << setw(22) << "Owner Name" 
         << setw(26) << "Email" 
         << setw(16) << "Phone" << "\n";
    cout << string(105, '-') << "\n";

    // Read and parse file using stringstream line by line
    while (getline(inFile, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string plate, type, yearStr, name, email, phone;

        getline(ss, plate, ',');
        getline(ss, type, ',');
        getline(ss, yearStr, ',');
        getline(ss, name, ',');
        getline(ss, email, ',');
        getline(ss, phone, ',');

        // Perform type conversion via stringstream if needed
        int year = 0;
        stringstream conversionStream(yearStr);
        conversionStream >> year;

        cout << left << setw(12) << plate 
             << setw(14) << type 
             << setw(8)  << year 
             << setw(22) << name 
             << setw(26) << email 
             << setw(16) << phone << "\n";
    }
    cout << string(105, '-') << "\n";
    inFile.close();
}

void searchRecord() {
    ifstream inFile("records.txt");
    if (!inFile) {
        cout << "\nNo records found to search through.\n";
        return;
    }

    string searchPlate;
    cout << "\nEnter Plate Number to search: ";
    cin >> searchPlate;

    string line;
    bool found = false;

    while (getline(inFile, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string plate, type, yearStr, name, email, phone;

        getline(ss, plate, ',');
        getline(ss, type, ',');
        getline(ss, yearStr, ',');
        getline(ss, name, ',');
        getline(ss, email, ',');
        getline(ss, phone, ',');

        if (plate == searchPlate) {
            found = true;
            cout << "\n=== Record Found ===\n";
            cout << "Plate Number : " << plate << "\n";
            cout << "Vehicle Type : " << type << "\n";
            cout << "Mfg Year     : " << yearStr << "\n";
            cout << "Owner Name   : " << name << "\n";
            cout << "Email        : " << email << "\n";
            cout << "Phone Number : " << phone << "\n";
            cout << "====================\n";
            break;
        }
    }

    if (!found) {
        cout << "\nVehicle with plate number \"" << searchPlate << "\" does not exist in the system.\n";
    }
    inFile.close();
}

int main() {
    int choice;
    do {
        cout << "\n=========================================\n";
        cout << " VEHICLE REGISTRATION & OWNER SYSTEM\n";
        cout << "=========================================\n";
        cout << "1. Register New Vehicle & Owner\n";
        cout << "2. View All Registered Records\n";
        cout << "3. Search Vehicle by Plate Number\n";
        cout << "4. Exit\n";
        cout << "Enter your choice (1-4): ";
        
        if (!(cin >> choice)) {
            cout << "Invalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addRecord();
                break;
            case 2:
                displayAllRecords();
                break;
            case 3:
                searchRecord();
                break;
            case 4:
                cout << "\nExiting system. Goodbye!\n";
                break;
            default:
                cout << "\nInvalid selection option! Try again.\n";
        }
    } while (choice != 4);

    return 0;
}
