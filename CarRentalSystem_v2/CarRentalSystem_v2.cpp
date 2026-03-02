#include <iostream>
#include <vector>
#include <string>
#include <memory>   // For Smart Pointers (Senior Level Memory Management)
#include <stdexcept> // For Defensive Error Handling

using namespace std;

/**
 * @brief CarType - Represents a Vehicle Entity.
 * Senior Note: We use Encapsulation to protect the "Core" data.
 */
class CarType {
private:
    string yearMakeModel;
    double hourlyRate;

public:
    CarType(string info, double rate) : yearMakeModel(info), hourlyRate(rate) {}

    string getInfo() const { return yearMakeModel; }
    double getRate() const { return hourlyRate; }
};

/**
 * @brief RentalManager - The "Siege Engine" of the system.
 * This replaces the "Chaos" of manual switch statements.
 */
class RentalManager {
private:
    // We use unique_ptr to prevent memory leaks automatically.
    vector<unique_ptr<CarType>> inventory;

public:
    void addVehicle(string info, double rate) {
        inventory.push_back(make_unique<CarType>(info, rate));
    }

    void displayInventory() {
        cout << "\n--- CURRENT FLEET DEPLOYMENT ---" << endl;
        for (size_t i = 0; i < inventory.size(); ++i) {
            cout << i + 1 << ". " << inventory[i]->getInfo() << endl;
        }
    }

    // Defensive Logic: One function replaces the entire 50-line switch statement
    void processSelection(int choice, int hours) {
        if (choice < 1 || choice > static_cast<int>(inventory.size())) {
            throw out_of_range("INVALID SELECTION: Unit does not exist in inventory.");
        }

        auto& selected = inventory[choice - 1];
        double total = selected->getRate() * hours;

        cout << "\n[PROTOCOL INITIATED]: " << selected->getInfo() << endl;
        cout << "[FINANCIAL]: Total Charges: $" << total << " (Rate: $" << selected->getRate() << "/hr)" << endl;
    }
};

int main() {
    RentalManager manager;

    // Phase 1: Population (Precision over Hardcoding)
    manager.addVehicle("2015 Ford F-150", 250.0);
    manager.addVehicle("2015 GMC Sierra 1500", 250.0);
    manager.addVehicle("2015 Toyota Tundra", 220.0);
    manager.addVehicle("2015 Toyota Tacoma", 180.0);

    manager.displayInventory();

    int selection, hours;
    cout << "\nSelect vehicle ID: ";
    if (!(cin >> selection)) return 1; // Basic Guard Clause

    cout << "Rental Duration (Hours): ";
    cin >> hours;

    try {
        // Phase 2: Execution (The Guardian Protocol)
        manager.processSelection(selection, hours);
    } 
    catch (const exception& e) {
        // Catching the Chaos
        cout << "[SYSTEM ALERT]: " << e.what() << endl;
    }

    return 0;
}