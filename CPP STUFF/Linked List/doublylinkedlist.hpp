#include <iostream>
#include <stdexcept>
#include "list.hpp"
#include "node.hpp"
using namespace std;

class DoublyLinkedList : public List {
    private:
        int Size = 0;
        node* head;
        node* tail;
    public: 
        DoublyLinkedList() {
            head = nullptr;
            tail = nullptr;
        }

        void addFirst(int num) {
            node* n = new node;
            n->elem = num;
            n->prev = nullptr;
            n->next = head;

            if(!head){
                head = tail = n;
            } else {
                head->prev = n;
                head = n;
            }
            Size++;
        }

        void addLast(int num) {
            node* n = new node;
            n->elem = num;
            n->next = nullptr;
            n->prev = tail;

            if(!head){
                head = tail = n;
            } else {
                tail->next = n;
                tail = n;
            }
            Size++;
        }

        int removeFirst() {
            if(Size == 0) throw logic_error("List is empty");
            node* temp = head;
            int res = temp->elem;
            if(head == tail){
                head = tail = nullptr;
            } else {
                head = head->next;
                head->prev = nullptr;
            }
            delete temp;
            Size--;
            return res;
        }

        int removeLast() {
            if(Size == 0) throw logic_error("List is empty");
            node* temp = tail;
            int res = temp->elem;
            if(head == tail){
                head = tail = nullptr;
            } else {
                tail = tail->prev;
                tail->next = nullptr;
            }
            delete temp;
            Size--;
            return res;
        }

        int get(int pos) {
            if(pos < 1 || pos > Size) throw logic_error("Invalid position");
            node* curr;
            if(pos <= Size / 2){
                curr = head;
                for(int i = 1; i < pos; i++){
                    curr = curr->next;
                }
            } else {
                curr = tail;
                for(int i = Size; i > pos; i--){
                    curr = curr->prev;
                }
            }
            return curr->elem;
        }

        int size() {
            return Size;
        }

        void print() {
            if(Size == 0){
                cout << "FROM HEAD: (none)" << endl << "FROM TAIL: (none)" << endl;
                return;
            }
            cout << "FROM HEAD: ";
            node* curr = head;
            while(curr != nullptr){
                cout << curr->elem << (curr->next != nullptr ? " - > " : " ");
                curr = curr->next;
            }

            cout << "FROM TAIL: ";
            curr = tail;
            while(curr != nullptr){
                cout << curr->elem << (curr->prev != nullptr ? " < - " : " ");
                curr = curr->prev;
            }
        }
};