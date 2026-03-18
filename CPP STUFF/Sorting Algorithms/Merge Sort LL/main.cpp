#include <iostream>
#include "linkedlist.h"
#include <bits/stdc++.h>

LinkedList* mergeSort(LinkedList*);

// WARNING! Do not modify this main function!
// Doing so will nullify your score for this activity.
int main(void) {
    LinkedList* list = new LinkedList();

    int length;
    cout << "Input length: ";
    cin >> length;

    int input;
    for (int i = 0; i < length; i++) {
        cout << "Enter element " << i + 1 << ": ";
      cin >> input;
      list->add(input);
    }
    list->print();

    list = mergeSort(list);
    return 0;
};

LinkedList* mergeSort(LinkedList* list) {
    // BASE CASE: When the list only contains one element.
    if (list->size() <= 1) {
        return list;
    }

    // Step 1 - DIVIDE
    LinkedList* firsthalf = new LinkedList();
    LinkedList* secondhalf = new LinkedList();
    // TODO: ...
    
    int ogSize = list->size();
    int nSize = ogSize;
    
    if(nSize % 2 == 0){
        nSize = nSize / 2;
    } else {
        nSize = (nSize / 2) + 1;
    }
    
    node* curr = list->head;
    for(int i = 1; i < nSize; i++){
        curr = curr->next;
    }
    secondhalf->head = curr->next;
    secondhalf->tail = list->tail;
    secondhalf->index = ogSize - nSize;
    
    firsthalf->head = list->head;
    firsthalf->tail = curr;
    firsthalf->tail->next = NULL;
    firsthalf->index = nSize;
    // Given: Step 2 - RECURSIVE CALL
    cout << "My first list: ";
    firsthalf->print();
    firsthalf = mergeSort(firsthalf);

    cout << "My second list: ";
    secondhalf->print();
    secondhalf = mergeSort(secondhalf);
    
    // Step 3 - COMBINE
    LinkedList* sorted = new LinkedList();
    // TODO: ...
    sorted->index = firsthalf->index + secondhalf->index;
    node* curr1 = firsthalf->head;
    node* curr2 = secondhalf->head;
    node* mergeHead = NULL; 
    node* mergedTail = NULL;
    
    while(curr1 != NULL && curr2 != NULL){
        node* nodeToMove = NULL;
        if(curr1->element <= curr2->element){
            nodeToMove = curr1;
            curr1 = curr1->next;
        } else {
            nodeToMove = curr2;
            curr2 = curr2->next;
        }
        nodeToMove->next = NULL;
        if(mergeHead == NULL){
            mergeHead = nodeToMove;
            mergedTail = nodeToMove;
        } else {
            mergedTail->next = nodeToMove;
            mergedTail = nodeToMove;
        }
    }
    if(curr1 != NULL) {
        if(mergeHead == NULL){
            mergeHead = curr1;
        } else {
            mergedTail->next = curr1;
        }
        mergedTail = firsthalf->tail;
    }
    if(curr2 != NULL) {
        if(mergeHead == NULL){
            mergeHead = curr2;
        } else {
            mergedTail->next = curr2;
        }
        mergedTail = secondhalf->tail;
    }
    sorted->head = mergeHead;
    sorted->tail = mergedTail;
    // print and return the sorted list
    cout << "SORTED: ";
    sorted->print();
    return sorted;
}