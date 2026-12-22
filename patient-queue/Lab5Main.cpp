#include <iostream>
#include <string>
#include "OTPRegister.h"
using namespace std;

int main() {
    OTPRegister patientList;
    string choice;

    while (choice != "4") {
        cout << "=======================" << endl;
        cout << "There are currently " << patientList.patientCount()
             << " patient(s) in the list" << endl << endl;
        cout << "Please choose an option:" << endl;
        cout << "1. Register Patient" << endl;
        cout << "2. Examine Patient" << endl;
        cout << "3. Display Patients" << endl;
        cout << "4. Quit" << endl;
        cout << ">> ";
        if (!getline(cin, choice)) break;

        if (choice == "1") {
            string name, healthCardNumber;
            cout << "=============\n[Register Patient]" << endl;
            bool valid;
            do { // checking if the name is actually a name
                cout << "Enter Name: ";
                if (!getline(cin, name)) return 0;
                valid = !name.empty();
                bool hasLetter = false;
                for (char c : name) {
                    if (isalpha(static_cast<unsigned char>(c)))
                        hasLetter = true;
                    else if (c != ' ')
                        valid = false;
                }
                if (!hasLetter)
                    valid = false;
                if (!valid)
                    cout << "Invalid name. Use only letters and spaces." << endl;
            } while (!valid);
            do { // checking if the ID is nuumbers
                cout << "Enter Health Card Number: ";
                if (!getline(cin, healthCardNumber))
                    return 0;
                valid = !healthCardNumber.empty();
                for (char c : healthCardNumber)
                    if (!isdigit(static_cast<unsigned char>(c)))
                        valid = false;
                if (!valid)
                    cout << "Invalid number. Use only digits." << endl;
            } while(!valid);
            patientList.addPatient(name, healthCardNumber);
        } else if (choice == "2") {
            cout << "=============\n[Examine Patient]" << endl;
            patientList.examinePatient();
        } else if (choice == "3") {
            cout << "=============\n[Display Patients]" << endl;
            patientList.displayPatients();
        } else if (choice == "4") {
            cout << ".. [Quiting]" << endl;
        } else {
            cout << "Invalid option." << endl;
        }
        cout << endl;
    }
    return 0;
}
