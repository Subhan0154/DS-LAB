#include <iostream>
#include <string>
using namespace std;

// Node structure representing a Product
struct Node {
    string productID;
    Node* next;

    Node(string id) {
        productID = id;
        next = nullptr;
    }
};

// Singly Linked List class for the Shopping Cart
class ShoppingCart {
private:
    Node* head;

public:
    ShoppingCart() {
        head = nullptr;
    }

    // 1 & 2. Add products to the shopping cart (stores Product ID)
    void addProduct(string id) {
        Node* newNode = new Node(id);
        if (head == nullptr) {
            head = newNode;
        } else {
            Node* temp = head;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
        cout << "Product " << id << " added to cart." << endl;
    }

    // 4. Remove a product using its Product ID
    void removeProduct(string id) {
        if (head == nullptr) {
            cout << "Cart is empty!" << endl;
            return;
        }

        // Case 1: Product to remove is the first node
        if (head->productID == id) {
            Node* temp = head;
            head = head->next;
            delete temp;
            cout << "\nRemove Product: " << id << endl;
            return;
        }

        // Case 2: Product is further down the list
        Node* current = head;
        Node* previous = nullptr;

        while (current != nullptr && current->productID != id) {
            previous = current;
            current = current->next;
        }

        // If product was not found
        if (current == nullptr) {
            cout << "\nProduct " << id << " not found in cart." << endl;
            return;
        }

        // Unlink the node and free memory
        previous->next = current->next;
        delete current;
        cout << "\nRemove Product: " << id << endl;
    }

    // 3 & 5. Display all products in the cart
    void displayCart() {
        if (head == nullptr) {
            cout << "Shopping Cart is empty." << endl;
            return;
        }

        cout << "Shopping Cart:" << endl;
        Node* current = head;
        while (current != nullptr) {
            cout << current->productID;
            if (current->next != nullptr) {
                cout << " -> ";
            }
            current = current->next;
        }
        cout << endl;
    }

    // Destructor to prevent memory leaks
    ~ShoppingCart() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

int main() {
    ShoppingCart cart;

    // Adding products
    cart.addProduct("P101");
    cart.addProduct("P205");
    cart.addProduct("P310");
    cart.addProduct("P415");

    // Display initial cart
    cout << endl;
    cart.displayCart();

    // Remove a specific product by ID
    cart.removeProduct("P310");

    // Display updated cart
    cout << endl;
    cout << "Updated Cart:" << endl;
    cart.displayCart();

    return 0;
}