#include <iostream>
using namespace std;

class Node
{
public:
    string player;
    Node* next;

    Node(string name)
    {
        player = name;
        next = 0;
    }
};

int main()
{
    // Create 5 player nodes
    Node* first = new Node("Ali");
    Node* second = new Node("Ahmed");
    Node* third = new Node("Usman");
    Node* fourth = new Node("Hamza");
    Node* fifth = new Node("Bilal");

    // Connect players
    first->next = second;
    second->next = third;
    third->next = fourth;
    fourth->next = fifth;

    // Circular connection
    fifth->next = first;

    // Display each player's turn once
    cout << "Player Turns:" << endl;

    Node* current = first;

    for (int i = 0; i < 5; i++)
    {
        cout << current->player << "'s turn" << endl;
        current = current->next;
    }

    // Show that last player returns to first
    cout << "\nAfter the last player:" << endl;
    cout << current->player << "'s turn again" << endl;

    return 0;
}
