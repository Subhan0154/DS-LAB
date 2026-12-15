#include <iostream>
using namespace std;

class Node
{
public:
    string image;
    Node* prev;
    Node* next;

    Node(string name)
    {
        image = name;
        prev = 0;
        next = 0;
    }
};

int main()
{
    // Create 5 image nodes
    Node* first = new Node("Image1.jpg");
    Node* second = new Node("Image2.jpg");
    Node* third = new Node("Image3.jpg");
    Node* fourth = new Node("Image4.jpg");
    Node* fifth = new Node("Image5.jpg");

    // Connect nodes
    first->next = second;

    second->prev = first;
    second->next = third;

    third->prev = second;
    third->next = fourth;

    fourth->prev = third;
    fourth->next = fifth;

    fifth->prev = fourth;

    // First -> Last using next
    cout << "Images (First -> Last):" << endl;

    Node* current = first;

    while (current != 0)
    {
        cout << current->image << endl;
        current = current->next;
    }

    // Last -> First using prev
    cout << "\nImages (Last -> First):" << endl;

    current = fifth;

    while (current != 0)
    {
        cout << current->image << endl;
        current = current->prev;
    }

    return 0;
}
