#include <iostream>
using namespace std;

// Node structure to represent each student
struct StudentNode {
    int rollNumber;
    StudentNode* next;

    StudentNode(int roll) {
        rollNumber = roll;
        next = nullptr;
    }
};

// Singly Linked List class
class StudentList {
private:
    StudentNode* head;

public:
    StudentList() {
        head = nullptr;
    }

    // Destructor to clean up allocated memory
    ~StudentList() {
        StudentNode* current = head;
        while (current != nullptr) {
            StudentNode* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    // 1 & 2. Add a new student's roll number at the end of the list
    void addStudent(int roll) {
        StudentNode* newNode = new StudentNode(roll);
        
        if (head == nullptr) {
            head = newNode;
            return;
        }

        StudentNode* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    // 3. Display all registered students
    void displayStudents() const {
        if (head == nullptr) {
            cout << "No students registered yet." << endl;
            return;
        }

        cout << "Registered Students:\n";
        StudentNode* temp = head;
        while (temp != nullptr) {
            cout << temp->rollNumber;
            if (temp->next != nullptr) {
                cout << " -> ";
            }
            temp = temp->next;
        }
        cout << endl;
    }

    // 4. Search for a student by Roll Number
    bool searchStudent(int roll) const {
        StudentNode* temp = head;
        while (temp != nullptr) {
            if (temp->rollNumber == roll) {
                return true;
            }
            temp = temp->next;
        }
        return false;
    }
};

int main() {
    StudentList registrationList;

    // Registering students
    registrationList.addStudent(101);
    registrationList.addStudent(105);
    registrationList.addStudent(108);
    registrationList.addStudent(112);

    // Display list of registered students
    registrationList.displayStudents();

    // Search for a roll number
    int searchRoll = 108;
    cout << "\nEnter Roll Number to Search: " << searchRoll << endl;

    if (registrationList.searchStudent(searchRoll)) {
        cout << "Student Found" << endl;
    } else {
        cout << "Student Not Found" << endl;
    }

    return 0;
}