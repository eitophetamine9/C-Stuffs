#include <iostream>
#include <stdexcept>
#include "doublylinkedlist.hpp"
#include "singlylinkedlist.hpp"
using namespace std;

int main() {
    cout << "Select Type (s/d): ";
    char type;
    cin >> type;
    
    List* list;
    if (type == 's') list = new SinglyLinkedList();
    else list = new DoublyLinkedList();

    char ch;
    int num, pos, res;
    do {
        try {
            cout << "Op: ";
            cin >> ch;
            switch (ch) {
                case 'f':
                    cin >> num;
                    list->addFirst(num);
                    break;
                case 'l':
                    cin >> num;
                    list->addLast(num);
                    break;
                case 'F':
                    res = list->removeFirst();
                    cout << "Removed: " << res << endl;
                    break;
                case 'L':
                    res = list->removeLast();
                    cout << "Removed: " << res << endl;
                    break;
                case 'g':
                    cin >> pos;
                    res = list->get(pos);
                    cout << "Elem at pos " << pos << ": " << res << endl;
                    break;
                case 's':
                    cout << "Size: " << list->size() << endl;
                    break;
                case 'p':
                    list->print();
                    break;
                case 'x':
                    cout << "Exiting...";
                    break;
                default:
                    cout << "Invalid operation" << endl;
            }
        } catch (exception& e) {
            cout << e.what() << endl;
        }
    } while (ch != 'x');

    return 0;
}