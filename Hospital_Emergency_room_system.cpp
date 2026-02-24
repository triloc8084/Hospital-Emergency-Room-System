#include <iostream>
#include <queue>
#include <fstream>
using namespace std;

// Simple Patient structure
struct Patient {
    string name;
    int age;
    string disease;
    int severity;
};

// Comparator class for max heap
struct Compare {
    bool operator()(Patient a, Patient b) {
        return a.severity < b.severity; // higher severity first
    }
};

class Hospital {
private:
    priority_queue<Patient, vector<Patient>, Compare> pq;

public:
    void addPatient() {
        Patient p;

        cout << "Enter Name: ";
        cin >> p.name;

        cout << "Enter Age: ";
        cin >> p.age;

        cout << "Enter Disease: ";
        cin >> p.disease;

        cout << "Enter Severity (1-5): ";
        cin >> p.severity;

        pq.push(p);
        saveToFile(p);

        cout << "Patient Added Successfully!\n\n";
    }

    void treatPatient() {
        if (pq.empty()) {
            cout << "No patients in emergency room.\n\n";
            return;
        }

        Patient p = pq.top();
        pq.pop();

        cout << "Treating Patient:\n";
        cout << "Name: " << p.name << endl;
        cout << "Age: " << p.age << endl;
        cout << "Disease: " << p.disease << endl;
        cout << "Severity: " << p.severity << endl;
        cout << "-----------------------------\n\n";
    }

    void viewPatients() {
        if (pq.empty()) {
            cout << "No patients waiting.\n\n";
            return;
        }

        priority_queue<Patient, vector<Patient>, Compare> temp = pq;

        cout << "Patients in Emergency Room:\n";
        while (!temp.empty()) {
            Patient p = temp.top();
            temp.pop();
            cout << p.name << " | Severity: " << p.severity << endl;
        }
        cout << "-----------------------------\n\n";
    }

    void saveToFile(Patient p) {
        ofstream file("records.txt", ios::app);
        file << p.name << " "
             << p.age << " "
             << p.disease << " "
             << p.severity << endl;
        file.close();
    }
};

int main() {
    Hospital hospital;
    int choice;

    do {
        cout << "===== Hospital Emergency Room =====\n";
        cout << "1. Add Patient\n";
        cout << "2. View Patients\n";
        cout << "3. Treat Patient\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
            hospital.addPatient();
        else if (choice == 2)
            hospital.viewPatients();
        else if (choice == 3)
            hospital.treatPatient();
        else if (choice == 4)
            cout << "Exiting System...\n";
        else
            cout << "Invalid Choice!\n";

    } while (choice != 4);

    return 0;
}