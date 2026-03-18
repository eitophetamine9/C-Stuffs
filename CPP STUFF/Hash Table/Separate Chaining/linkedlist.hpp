#include "node.hpp"
#include <iostream>
using namespace std;
class LinkedList {
	// IMPLEMENT ME
	private:
	node* head;
	int size;
	public:
	LinkedList(){
	    head = nullptr;
	    size = 0;
	}
	
	void insert(string key){
	    node* n = new node;
	    n->elem = key;
	    
	    if(head == nullptr){
	        n->next = head;
	        head = n;
	    } else {
	        node* curr = head;
	        while(curr){
	            if(curr->next == nullptr){
	                curr->next = n;
	                n->next = nullptr;
	            }
	            curr = curr->next;
	        }
	    }
	    size++;
	}
	
	bool hasVal(string key){
	    node* curr = head;
	    while(curr){
	        if(curr->elem == key) return true;
	        curr = curr->next;
	    }
	    return false;
	}
	
	bool remove(string key){
	    node* curr = head;
	    node* prev = nullptr;
	    while(curr){
	        if(curr->elem == key){
	            if(prev) prev->next = curr->next;
	            else head = curr->next;
	            delete curr;
	            size--;
	            return true;
	        }
	        prev = curr;
	        curr = curr->next;
	    }
	    return false;
	}
	
	int getSize(){return size;}
	
	void print(){
	    node* curr = head;
	    while(curr){
	        cout << "\t" << curr->elem;
	        curr = curr->next;
	    }
	}
};