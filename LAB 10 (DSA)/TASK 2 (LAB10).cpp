#include <iostream>
#include <string>
using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    bool isOccupied;

    Book() {
        id = -1;
        title = "";
        author = "";
        isOccupied = false;
    }
};

class LibraryHashTable {
private:
    static const int SIZE = 10;
    Book table[SIZE];

    int hashFunction(int id) {
        return id % SIZE;
    }

public:
    void insert(int id, string title, string author) {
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
        table[index].title = title;
        table[index].author = author;
        table[index].isOccupied = true;
    }

    void display() {
        cout << "Index\tBook ID\t\tTitle\t\t\tAuthor" << endl;
        for (int i = 0; i < SIZE; i++) {
            cout << i << "\t";
            if (table[i].isOccupied) {
                cout << table[i].id << "\t\t" << table[i].title << "\t\t" << table[i].author << endl;
            } else {
                cout << "Empty" << endl;
            }
        }
    }
};

int main() {
    LibraryHashTable library;

    library.insert(301, "Data Structures", "Mark Allen");
    library.insert(311, "C++ Programming", "Bjarne");
    library.insert(321, "Database Systems", "Elmasri");
    library.insert(305, "Computer Networks", "Tanenbaum");
    library.insert(315, "Operating Systems", "Galvin");
    library.insert(308, "Artificial Intelligence", "Russell");

    library.display();

    return 0;
}
