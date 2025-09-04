#include <iostream>
#include <string>
using namespace std;

// Class 1: SmartMeter
class SmartMeter {
private:
    int meterId;
    float freeUnits;
    float consumedUnits;

public:
    SmartMeter(int id, float freeU) {
        meterId = id;
        freeUnits = freeU;
        consumedUnits = 0;
    }

    void recordConsumption(float units) {
        consumedUnits += units;
    }

    float calculateBill(float ratePerUnit) {
        float chargeableUnits = (consumedUnits > freeUnits) ? (consumedUnits - freeUnits) : 0;
        return chargeableUnits * ratePerUnit;
    }

    int getMeterId() {
        return meterId;
    }

    float getConsumedUnits() {
        return consumedUnits;
    }

    void showDetails() {
        cout << "SmartMeter ID: " << meterId 
             << " | Free Units: " << freeUnits 
             << " | Consumed Units: " << consumedUnits << endl;
    }
};

// Class 2: User
class User {
private:
    int userId;
    string address;
    float billAmount;
    SmartMeter meter;  // Composition: User has a SmartMeter

public:
    User(int id, string addr, int meterId, float freeUnits) 
        : userId(id), address(addr), meter(meterId, freeUnits) {
        billAmount = 0;
    }

    void consume(float units) {
        meter.recordConsumption(units);
    }

    void generateBill(float ratePerUnit) {
        billAmount = meter.calculateBill(ratePerUnit);
    }

    void showUserDetails() {
        cout << "User ID: " << userId << " | Address: " << address 
             << " | Bill: " << billAmount << " Rs" << endl;
        meter.showDetails();
    }
};

// Main Program
int main() {
    // Create User with SmartMeter
    User user1(101, "Sector 14, Smart City", 5001, 50); // 50 free units

    // Simulate electricity consumption
    user1.consume(40);   // Below free units
    user1.consume(30);   // Total = 70 units

    // Generate bill at Rs. 5 per unit
    user1.generateBill(5.0);

    // Show details
    cout << "---- User Energy Details ----" << endl;
    user1.showUserDetails();

    return 0;
}
