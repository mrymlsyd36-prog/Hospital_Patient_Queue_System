#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <limits>

using namespace std;

struct Patient {
    int id;
    string name;
    int priority; // 2 = Emergency, 1 = Normal
    long long arrivalOrder;
};

struct CompareEmergency {
    bool operator()(const Patient& a, const Patient& b) const {
        if (a.priority != b.priority)
            return a.priority < b.priority;
        return a.arrivalOrder > b.arrivalOrder;
    }
};

void addPatient(priority_queue<Patient, vector<Patient>, CompareEmergency>& emergencyQueue,
                queue<Patient>& normalQueue,
                long long& orderCounter) {
    int id;
    string name;
    int priority;

    cout << "Enter Patient ID: ";
    while (!(cin >> id)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid ID. Enter a valid number: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Patient Name: ";
    getline(cin, name);
    while (name.empty()) {
        cout << "Name cannot be empty. Enter Patient Name: ";
        getline(cin, name);
    }

    cout << "Enter Priority (2 = Emergency, 1 = Normal): ";
    while (!(cin >> priority) || (priority != 1 && priority != 2)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid priority. Enter 2 for Emergency or 1 for Normal: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    Patient p{id, name, priority, ++orderCounter};

    if (priority == 2) {
        emergencyQueue.push(p);
        cout << "Patient added to Emergency queue.\n";
    } else {
        normalQueue.push(p);
        cout << "Patient added to Normal queue.\n";
    }
}

void callNext(priority_queue<Patient, vector<Patient>, CompareEmergency>& emergencyQueue,
              queue<Patient>& normalQueue) {
    if (!emergencyQueue.empty()) {
        Patient p = emergencyQueue.top();
        emergencyQueue.pop();
        cout << "[EMERGENCY CALL] ID: " << p.id
             << " | Name: " << p.name
             << " | Priority: " << p.priority << "\n";
    } else if (!normalQueue.empty()) {
        Patient p = normalQueue.front();
        normalQueue.pop();
        cout << "[NORMAL CALL] ID: " << p.id
             << " | Name: " << p.name
             << " | Priority: " << p.priority << "\n";
    } else {
        cout << "No patients waiting in either queue.\n";
    }
}

void searchPatient(priority_queue<Patient, vector<Patient>, CompareEmergency> emergencyCopy,
                   queue<Patient> normalCopy,
                   int targetId) {
    int pos = 1;
    while (!emergencyCopy.empty()) {
        Patient p = emergencyCopy.top();
        emergencyCopy.pop();
        if (p.id == targetId) {
            cout << "Found in Emergency Queue at position " << pos
                 << " | Name: " << p.name << "\n";
            return;
        }
        pos++;
    }

    pos = 1;
    while (!normalCopy.empty()) {
        Patient p = normalCopy.front();
        normalCopy.pop();
        if (p.id == targetId) {
            cout << "Found in Normal Queue at position " << pos
                 << " | Name: " << p.name << "\n";
            return;
        }
        pos++;
    }

    cout << "Patient with ID " << targetId << " was not found.\n";
}

void showQueues(priority_queue<Patient, vector<Patient>, CompareEmergency> emergencyCopy,
                queue<Patient> normalCopy) {
    cout << "\n--- Emergency Queue (Priority 2) ---\n";
    if (emergencyCopy.empty()) {
        cout << "Empty\n";
    } else {
        int idx = 1;
        while (!emergencyCopy.empty()) {
            Patient p = emergencyCopy.top();
            emergencyCopy.pop();
            cout << idx++ << ". ID: " << p.id << " | Name: " << p.name << "\n";
        }
    }

    cout << "\n--- Normal Queue (Priority 1) ---\n";
    if (normalCopy.empty()) {
        cout << "Empty\n";
    } else {
        int idx = 1;
        while (!normalCopy.empty()) {
            Patient p = normalCopy.front();
            normalCopy.pop();
            cout << idx++ << ". ID: " << p.id << " | Name: " << p.name << "\n";
        }
    }
    cout << "\n";
}

int main() {
    priority_queue<Patient, vector<Patient>, CompareEmergency> emergencyQueue;
    queue<Patient> normalQueue;
    long long orderCounter = 0;
    int choice;

    do {
        cout << "==============================\n";
        cout << " Hospital Patient Queue System\n";
        cout << "==============================\n";
        cout << "1. Add Patient\n";
        cout << "2. Call Next Patient\n";
        cout << "3. Search Patient by ID\n";
        cout << "4. Show Queues\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice. Please enter a number from 1 to 5.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                addPatient(emergencyQueue, normalQueue, orderCounter);
                break;
            case 2:
                callNext(emergencyQueue, normalQueue);
                break;
            case 3: {
                int targetId;
                cout << "Enter Patient ID to search: ";
                while (!(cin >> targetId)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid ID. Enter a valid number: ";
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                searchPatient(emergencyQueue, normalQueue, targetId);
                break;
            }
            case 4:
                showQueues(emergencyQueue, normalQueue);
                break;
            case 5:
                cout << "Exiting system...\n";
                break;
            default:
                cout << "Invalid choice. Please select between 1 and 5.\n";
                break;
        }
    } while (choice != 5);

    return 0;
}
