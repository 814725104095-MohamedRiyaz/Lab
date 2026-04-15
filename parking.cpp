#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

class Parking {
private:
    string vehicleNumber;
    string vehicleType;
    int entryHour, entryMinute;
    int exitHour, exitMinute;
    int totalMinutes;

public:
    void getDetails() {
        cout << "===== VEHICLE PARKING SYSTEM =====" << endl;

        cout << "Enter Vehicle Number: ";
        cin >> vehicleNumber;

        cout << "Enter Vehicle Type (Bike/Car/Bus): ";
        cin >> vehicleType;

        cout << "Enter Entry Time (HH MM): ";
        cin >> entryHour >> entryMinute;

        cout << "Enter Exit Time (HH MM): ";
        cin >> exitHour >> exitMinute;
    }

    void calculateTime() {
        int entryTotal = entryHour * 60 + entryMinute;
        int exitTotal = exitHour * 60 + exitMinute;

        totalMinutes = exitTotal - entryTotal;

        if (totalMinutes < 0) {
            totalMinutes += 24 * 60; // Handle next day exit
        }
    }

    int calculateCharge() {
        int hours = totalMinutes / 60;
        if (totalMinutes % 60 != 0)
            hours++; // round up

        int baseCharge, extraRate;

        if (vehicleType == "Bike" || vehicleType == "bike") {
            baseCharge = 10;
            extraRate = 5;
        } 
        else if (vehicleType == "Car" || vehicleType == "car") {
            baseCharge = 20;
            extraRate = 10;
        } 
        else {
            baseCharge = 30; // Bus or others
            extraRate = 15;
        }

        if (hours <= 2)
            return baseCharge;
        else
            return baseCharge + (hours - 2) * extraRate;
    }

    void displayReceipt() {
        calculateTime();
        int charge = calculateCharge();

        cout << "\n===== PARKING RECEIPT =====" << endl;
        cout << "Vehicle Number : " << vehicleNumber << endl;
        cout << "Vehicle Type : " << vehicleType << endl;

        cout << "Entry Time : " 
             << setw(2) << setfill('0') << entryHour << ":" 
             << setw(2) << entryMinute << endl;

        cout << "Exit Time : " 
             << setw(2) << setfill('0') << exitHour << ":" 
             << setw(2) << exitMinute << endl;

        cout << "Total Time : " << totalMinutes / 60 
             << " hours " << totalMinutes % 60 << " minutes" << endl;

        cout << "Total Charge : Rs. " << charge << endl;
        cout << "============================" << endl;
    }
};

int main() {
    Parking p;
    char choice;

    do {
        p.getDetails();
        p.displayReceipt();

        cout << "\nDo you want to enter another record? (y/n): ";
        cin >> choice;

    } while (choice == 'y' || choice == 'Y');

    cout << "\nThank you for using Parking System!" << endl;

    return 0;
}
