#include <iostream>
#include <stdexcept>
#include "list.hpp"
#include "node.hpp"
using namespace std;

class SinglyLinkedList : public List {
    private:
        int Size = 0;
        node* head;
        node* tail;
    public:
        SinglyLinkedList() {
            head = nullptr;
            tail = nullptr;
        }

        void addFirst(int num) {
            node* n = new node;
            n->elem = num;
            n->next = head;
            n->prev = nullptr;
            head = n;
            if(tail == nullptr) 
                tail = n;
            Size++;
        }

        void addLast(int num) {
            node* n = new node;
            n->elem = num;
            n->next = nullptr;
            n->prev = nullptr;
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
            head = head->next;
            if (head == nullptr){
                tail = nullptr;
            }

            delete temp;
            Size--;
            return res;
        }

        int removeLast() {
            if(Size == 0) throw logic_error("List is empty");
            int res = tail->elem;
            if(head == tail){
                delete head;
                head = tail = nullptr;
            } else {
                node* curr = head;
                while(curr->next != tail){
                    curr = curr->next;
                }

                delete tail;
                tail = curr;
                tail->next = nullptr;
            }
            Size--;
            return res;
        }

        int get(int pos) {
            if(pos < 1 || pos > Size) throw logic_error("Invalid position");
            node* curr = head;
            for(int i = 1; i < pos; i++){
                curr = curr->next;
            }
            return curr->elem;
        }

        int size() {return Size;}

        void print(){
            if(Size == 0){
                cout << "FROM HEAD: (none)" << endl;
                return;
            }

            cout << "FROM HEAD: ";
            node* curr = head;
            while(curr != nullptr){
                cout << curr->elem << (curr->next != nullptr ? " -> " : " ");
                curr = curr->next;
            }
            cout << endl;
        }
        
};