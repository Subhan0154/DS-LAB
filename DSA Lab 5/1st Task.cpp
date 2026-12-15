#include <iostream>
using namespace std;

class Node
{
public:
    string website;
    Node* prev;
    Node* next;

    Node(string name)
    {
        website = name;
        prev = 0;
        next = 0;
    }
};

int main()
{
    Node* first = new Node("Google");
    Node* second = new Node("YouTube");
    Node* third = new Node("GitHub");
    Node* fourth = new Node("Wikipedia");
    Node* fifth = new Node("ChatGPT");

    // Connecting nodes
    first->next = second;

    second->prev = first;
    second->next = third;

    third->prev = second;
    third->next = fourth;

    fourth->prev = third;
    fourth->next = fifth;

    fifth->prev = fourth;

    // First -> Last
    cout << "Browser History (First -> Last):" << endl;

    Node* current = first;

    while (current != 0)
    {
        cout << current->website << endl;
        current = current->next;
    }

    // Last -> First
    cout << "\nBrowser History (Last -> First):" << endl;

    current = fifth;

    while (current != 0)
    {
        cout << current->website << endl;
        current = current->prev;
    }

    return 0;
}
