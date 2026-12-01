#include <iostream>
#include <string>
using namespace std;

class Order {
public:
    int id;
    string customerName;
    string productName;
    bool isOccupied;

    Order() {
        id = -1;
        customerName = "";
        productName = "";
        isOccupied = false;
    }
};

class OrderHashTable {
private:
    static const int SIZE = 10;
    Order table[SIZE];

    int hashFunction(int id) {
        return id % SIZE;
    }

public:
    void insert(int id, string customerName, string productName) {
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
        table[index].customerName = customerName;
        table[index].productName = productName;
        table[index].isOccupied = true;
    }

    void display() {
        cout << "Index\tOrder ID\tCustomer\tProduct" << endl;
        for (int i = 0; i < SIZE; i++) {
            cout << i << "\t";
            if (table[i].isOccupied) {
                cout << table[i].id << "\t\t" << table[i].customerName << "\t\t" << table[i].productName << endl;
            } else {
                cout << "Empty" << endl;
            }
        }
    }
};

int main() {
    OrderHashTable orders;

    orders.insert(501, "Ali", "Laptop");
    orders.insert(511, "Ahmed", "Mobile");
    orders.insert(521, "Sara", "Headphones");
    orders.insert(506, "Bilal", "Keyboard");
    orders.insert(516, "Ayesha", "Mouse");
    orders.insert(526, "Hassan", "Monitor");
    orders.insert(508, "Fatima", "Printer");
    orders.insert(518, "Usman", "Tablet");

    orders.display();

    return 0;
}

