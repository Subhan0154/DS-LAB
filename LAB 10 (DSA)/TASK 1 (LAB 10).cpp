#include <iostream>
#include <string>
using namespace std;

class Patient {
public:
    int id;
    string name;
    string disease;
    bool isOccupied;

    Patient() {
        id = -1;
        name = "";
        disease = "";
        isOccupied = false;
    }
};

class HospitalHashTable {
private:
    static const int SIZE = 10;
    Patient table[SIZE];

    int hashFunction(int id) {
        return id % SIZE;
    }

public:
    void insert(int id, string name, string disease) {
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
        table[index].name = name;
        table[index].disease = disease;
        table[index].isOccupied = true;
    }

    void display() {
        cout << "Index\tPatient ID\tName\tDisease" << endl;
        for (int i = 0; i < SIZE; i++) {
            cout << i << "\t";
            if (table[i].isOccupied) {
                cout << table[i].id << "\t\t" << table[i].name << "\t" << table[i].disease << endl;
            } else {
                cout << "Empty" << endl;
            }
        }
    }
};

int main() {
    HospitalHashTable hospital;

    hospital.insert(201, "Ahmed", "Fever");
    hospital.insert(211, "Sara", "Flu");
    hospital.insert(221, "Ali", "Diabetes");
    hospital.insert(205, "Hassan", "Allergy");
    hospital.insert(215, "Ayesha", "Asthma");
    hospital.insert(208, "Bilal", "Fever");

    hospital.display();

    return 0;
}
