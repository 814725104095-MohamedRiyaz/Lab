#include <iostream>
using namespace std;

class Parking {
public:
    int hours;

    int charge() {
        if (hours <= 2)
            return 20;
        else
            return 20 + (hours - 2) * 10;
    }
};

int main() {
    Parking p;

    cout << "Enter parking hours: ";
    cin >> p.hours;

    int total = p.charge();

    cout << "Hours: " << p.hours << endl;
    cout << "Charge: " << total << endl;

    return 0;
}