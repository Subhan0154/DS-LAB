#include <iostream>
#include <string>
using namespace std;

// Node structure representing a Patient
struct Node {
    string patientID;
    Node* next;

    Node(string id) {
        patientID = id;
        next = nullptr;
    }
};

// Singly Linked List class for the Queue
class PatientQueue {
private:
    Node* head;
    Node* tail;

public:
    PatientQueue() {
        head = nullptr;
        tail = nullptr;
    }

    // 1. Add a new patient at the end of the list
    void addPatient(string id) {
        Node* newNode = new Node(id);
        if (head == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        cout << "Patient " << id << " added to the queue." << endl;
    }

    // 4. Remove the first patient when the doctor attends to them
    void attendPatient() {
        if (head == nullptr) {
            cout << "No patients in the queue!" << endl;
            return;
        }

        Node* temp = head;
        cout << "\nDoctor attended patient: " << temp->patientID << endl;
        head = head->next;

        if (head == nullptr) {
            tail = nullptr;
        }

        delete temp;
    }

    // 3 & 5. Display all patients waiting
    void displayQueue() {
        if (head == nullptr) {
            cout << "Waiting Patients: None" << endl;
            return;
        }

        cout << "Waiting Patients:" << endl;
        Node* current = head;
        while (current != nullptr) {
            cout << current->patientID;
            if (current->next != nullptr) {
                cout << " -> ";
            }
            current = current->next;
        }
        cout << endl;
    }

    // Destructor to free memory
    ~PatientQueue() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

int main() {
    PatientQueue queue;

    // Adding patients
    queue.addPatient("P101");
    queue.addPatient("P102");
    queue.addPatient("P103");
    queue.addPatient("P104");

    // Display initial waiting list
    cout << endl;
    queue.displayQueue();

    // Remove first patient when doctor attends
    queue.attendPatient();

    // Display updated waiting list
    cout << endl;
    queue.displayQueue();

    return 0;
}