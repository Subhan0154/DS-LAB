#include <iostream>
using namespace std;

class Node
{
public:
    string song;
    Node* next;

    Node(string name)
    {
        song = name;
        next = 0;
    }
};

int main()
{
    // Create 5 song nodes
    Node* first = new Node("Believer");
    Node* second = new Node("Perfect");
    Node* third = new Node("Shape of You");
    Node* fourth = new Node("Faded");
    Node* fifth = new Node("See You Again");

    // Connect the songs
    first->next = second;
    second->next = third;
    third->next = fourth;
    fourth->next = fifth;

    // Circular connection
    fifth->next = first;

    // Display all songs once
    cout << "Playlist:" << endl;

    Node* current = first;

    for (int i = 0; i < 5; i++)
    {
        cout << current->song << endl;
        current = current->next;
    }

    // Play playlist for 2 complete rounds
    cout << "\nPlaying Playlist - 2 Rounds:" << endl;

    current = first;

    for (int i = 0; i < 10; i++)
    {
        cout << "Playing: " << current->song << endl;
        current = current->next;
    }

    return 0;
}
