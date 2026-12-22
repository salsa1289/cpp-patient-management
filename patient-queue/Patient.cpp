#include "Patient.h"
#include <iostream>
#include <iomanip>
using namespace std;

Patient::Patient(string patientName, string cardNumber) {
    name = patientName;
    healthCardNumber = cardNumber;
    condition = "UNKNOWN";
    dilation = 0;
}
string Patient::getName() const { return name; }
string Patient::getHealthCardNumber() const { return healthCardNumber; }
string Patient::getCondition() const { return condition; }
double Patient::getDilation() const { return dilation; }
void Patient::setDilation(double value) { dilation = value; }
void Patient::setCondition(string value) { condition = value; }
void Patient::display() const { cout << left << setw(15) << name << setw(10) << healthCardNumber << setw(10) << dilation << condition << endl; }


