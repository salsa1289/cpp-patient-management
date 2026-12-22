
#include "OTPRegister.h"
#include <iostream>
#include <limits>
using namespace std;

OTPRegister::~OTPRegister() {
    while (!q.empty()) {
        delete q.front();
        q.pop_front();
    }
}

void OTPRegister::addPatient(string name, string healthCardNumber) {
    Patient *patient = new Patient(name, healthCardNumber);
    q.push_back(patient);
    cout << ".. [Registering]" << endl;
}

void OTPRegister::examinePatient() {
    if (q.empty()) {
        cout << "No patients to examine." << endl;
        return;
    }
    Patient *patient = q.front();
    q.pop_front();
    cout << "Name: " << patient->getName() << endl;
    cout << "Health Card Number: " << patient->getHealthCardNumber() << endl;

    double dilation;
    cout << "Enter Cervix Dilation: ";
    while (!(cin >> dilation) || cin.peek() != '\n' || dilation < 0 || dilation > 10) {
        cout << "Invalid dilation. Enter 0 to 10: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    patient->setDilation(dilation);
    if (dilation >= 4) {
        patient->setCondition("ADMIT");
        cout << ".. [Admitting]" << endl;
        patient->display();
        delete patient;
    } else {
        patient->setCondition("LABOUR");
        q.push_back(patient);
        cout << ".. [Going back to queue]" << endl;
    }
}

void OTPRegister::displayPatients() const {
    for (size_t i = 0; i < q.size(); i++) {
        q[i]->display();
    }
}

int OTPRegister::patientCount() const { return static_cast<int>(q.size()); }
