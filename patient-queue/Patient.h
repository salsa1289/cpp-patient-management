#ifndef PATIENT_H
#define PATIENT_H
#include <string>
using namespace std;

class Patient {
private:
    string name;
    string healthCardNumber;
    string condition;
    double dilation;
public:
    Patient(string patientName, string cardNumber);
    string getName() const;
    string getHealthCardNumber() const;
    string getCondition() const;
    double getDilation() const;
    void setDilation(double value);
    void setCondition(string value);
    void display() const;
};
#endif


