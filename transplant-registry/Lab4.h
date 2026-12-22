#ifndef LAB4_H
#define LAB4_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <cstring>
#include <cstdlib>
#include <iomanip>
#include <string>

using namespace std;

const int MAX_PATIENTS = 100;

enum BloodType { A, AB, O, B };
enum OrganType { Heart, Kidney, Lung, Liver };

struct PatientRecord {
    string firstName;
    string surName;
    BloodType bloodType;
    OrganType organType;
    int age;
    int yearAdded;
};

bool parseBloodType(const string& value, BloodType& result);
bool parseOrganType(const string& value, OrganType& result);
string bloodTypeToString(BloodType value);
string organTypeToString(OrganType value);
bool readPatient(istream& input, PatientRecord& patient);
void addPatient(PatientRecord patients[], int& count);
void showPatients(const PatientRecord patients[], int count);
bool savePatients(const PatientRecord patients[], int count, const string& filename);
bool loadPatients(PatientRecord patients[], int& count, const string& filename);
void showMenu(int count);

#endif /* LAB4_H */
