#ifndef OTPREGISTER_H
#define OTPREGISTER_H
#include <deque>
#include <string>
#include "Patient.h"
using namespace std;

class OTPRegister {
private:
    deque<Patient *> q;
public:
    ~OTPRegister();
    void addPatient(string name, string healthCardNumber);
    void examinePatient();
    void displayPatients() const;
    int patientCount() const;
};
#endif
