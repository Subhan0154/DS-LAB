#include <iostream>
#include <string>
using namespace std;

class Registration {
public:
    int id;
    string studentName;
    string courseCode;
    bool isOccupied;

    Registration() {
        id = -1;
        studentName = "";
        courseCode = "";
        isOccupied = false;
    }
};

class CourseHashTable {
private:
    static const int SIZE = 10;
    Registration table[SIZE];

    int hashFunction(int id) {
        return id % SIZE;
    }

public:
    void insert(int id, string studentName, string courseCode) {
        int index = hashFunction(id);
        int startIndex = index;

        while (table[index].isOccupied) {
            index = (index + 1) % SIZE;
            if (index == startIndex) {
                cout << "Hash Table is full" << endl;
                return;
            }
        }

        table[index].id = id;
        table[index].studentName = studentName;
        table[index].courseCode = courseCode;
        table[index].isOccupied = true;
    }

    void display() {
        cout << "Index\tReg ID\tStudent Name\tCourse Code" << endl;
        for (int i = 0; i < SIZE; i++) {
            cout << i << "\t";
            if (table[i].isOccupied) {
                cout << table[i].id << "\t" << table[i].studentName << "\t\t" << table[i].courseCode << endl;
            } else {
                cout << "Empty" << endl;
            }
        }
    }
};

int main() {
    CourseHashTable courses;

    courses.insert(401, "Usman", "CS101");
    courses.insert(411, "Fatima", "AI201");
    courses.insert(421, "Hamza", "SE301");
    courses.insert(406, "Zain", "CS102");
    courses.insert(416, "Maryam", "A1202");
    courses.insert(426, "Hassan", "SE302");
    courses.insert(408, "Ayesha", "CS103");

    courses.display();

    return 0;
}
