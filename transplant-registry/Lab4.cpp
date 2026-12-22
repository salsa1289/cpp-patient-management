#include "Lab4.h"
#include <cctype>
#include <limits>

// Convert input to lowercase to accept names
string toLowerCase(string value) {
    for (size_t i = 0; i < value.length(); i++) {
        value[i] = static_cast<char>(tolower(static_cast<unsigned char>(value[i])));
    }
    return value;
}

bool parseBloodType(const string& value, BloodType& result) {
    string text = toLowerCase(value);
    if (text == "a") result = A;
    else if (text == "ab") result = AB;
    else if (text == "o") result = O;
    else if (text == "b") result = B;
    else return false;
    return true;
}

bool parseOrganType(const string& value, OrganType& result) {
    string text = toLowerCase(value);
    if (text == "heart") result = Heart;
    else if (text == "kidney") result = Kidney;
    else if (text == "lung") result = Lung;
    else if (text == "liver") result = Liver;
    else return false;
    return true;
}

string bloodTypeToString(BloodType value) {
    switch (value) {
        case A: return "A";
        case AB: return "AB";
        case O: return "O";
        case B: return "B";
    }
    return "Unknown";
}

string organTypeToString(OrganType value) {
    switch (value) {
        case Heart: return "Heart";
        case Kidney: return "Kidney";
        case Lung: return "Lung";
        case Liver: return "Liver";
    }
    return "Unknown";
}

// Read a complete patient record from an input stream.
bool readPatient(istream& input, PatientRecord& patient) {
    string blood, organ;
    if (!(input >> patient.firstName >> patient.surName >> blood >> organ
                >> patient.age >> patient.yearAdded)) return false;
    if (!parseBloodType(blood, patient.bloodType) ||
        !parseOrganType(organ, patient.organType)) return false;
    if (patient.age < 0 || patient.age > 150 || patient.yearAdded < 0) return false;
    return true;
}

void addPatient(PatientRecord patients[], int& count) {
    cout << "=============\n[Add Patient]\n";
    if (count >= MAX_PATIENTS) {
        cout << "The patient list is full.\n";
        return;
    }
    cout << "Please enter the Patient Record:\n\n";
    cout << "(FirstName LastName BloodType Organ Age YearAdded)\n";
    string line;
    if (!getline(cin >> ws, line)) return;
    istringstream input(line);
    PatientRecord patient;
    string extra;
    if (!readPatient(input, patient) || (input >> extra)) {
        cout << "Invalid record. Please try again.\n";
        return;
    }
    patients[count] = patient;
    count++;
    cout << ".. [Adding]\n";
}

void showPatients(const PatientRecord patients[], int count) {
    cout << "[Show List of Patients]\n";
    cout << left << setw(6) << "ID" << setw(20) << "Name"
         << setw(8) << "Blood" << setw(10) << "Organ"
         << setw(10) << "Age" << "Year added\n";
    cout << string(65, '-') << '\n';
    for (int i = 0; i < count; i++) {
        string name = patients[i].surName + ", " + patients[i].firstName.substr(0, 1);
        cout << left << setw(6) << i + 1 << setw(20) << name
             << setw(8) << bloodTypeToString(patients[i].bloodType)
             << setw(10) << organTypeToString(patients[i].organType)
             << setw(10) << patients[i].age << patients[i].yearAdded << '\n';
    }
}

bool savePatients(const PatientRecord patients[], int count, const string& filename) {
    ofstream output(filename.c_str());
    if (!output) return false;
    output << "Patients " << count << '\n';
    for (int i = 0; i < count; i++) {
        output << patients[i].firstName << ' ' << patients[i].surName << ' '
               << bloodTypeToString(patients[i].bloodType) << ' '
               << toLowerCase(organTypeToString(patients[i].organType)) << ' '
               << patients[i].age << ' ' << patients[i].yearAdded << '\n';
    }
    output.close();
    return output.good();
}

bool loadPatients(PatientRecord patients[], int& count, const string& filename) {
    ifstream input(filename.c_str());
    if (!input) return false;
    string heading;
    int fileCount;
    if (!(input >> heading >> fileCount) || heading != "Patients" ||
        fileCount < 0 || fileCount > MAX_PATIENTS) return false;
    PatientRecord temporary[MAX_PATIENTS];
    for (int i = 0; i < fileCount; i++) {
        if (!readPatient(input, temporary[i])) return false;
    }
    string extra;
    if (input >> extra) return false;
    for (int i = 0; i < fileCount; i++) patients[i] = temporary[i];
    count = fileCount;
    input.close();
    return true;
}

void showMenu(int count) {
    cout << "=======================\n";
    cout << "[Organ Transplant List]\n";
    cout << "There are currently " << count << " patient(s) in the list\n\n";
    cout << "Please choose an option:\n";
    cout << "1. Add Patient\n";
    cout << "2. Show List of Patients\n";
    cout << "3. Save List of Patients\n";
    cout << "4. Quit\n>> ";
}

int main(int argc, char* argv[]) {
    PatientRecord patients[MAX_PATIENTS];
    int count = 0;
    const string filename = "transplantPatients.txt";

    if (argc > 1 && !loadPatients(patients, count, argv[1])) {
        cerr << "Could not load patient records from " << argv[1] << ".\n";
    }

    int choice;
    while (true) {
        showMenu(count);
        if (!(cin >> choice)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid menu option.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        switch (choice) {
            case 1:
                addPatient(patients, count);
                break;
            case 2:
                showPatients(patients, count);
                break;
            case 3:
                if (savePatients(patients, count, filename))
                    cout << "[Save List of Patients] (File: " << filename << ")\n";
                else
                    cout << "Error: Could not save patient.\n";
                break;
            case 4:
                cout << "Quitting..\n";
                return 0;
            default:
                cout << "Invalid menu option.\n";
        }
    }
    return 0;
}
