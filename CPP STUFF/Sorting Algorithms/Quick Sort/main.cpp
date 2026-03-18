#include <iostream>
using namespace std;

int* array;
int n;
void print();
void sort_pivot(int, int);

int main(void) {
    // Hey there, start typing your C++ code here...
    cout << "Enter number of elements: ";
    cin >> n;
    array = (int*) malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        cout << "Enter element " << i+1 << ": ";
        cin >> array[i];
    }

    sort_pivot(0, n-1);
    cout << "Finish: ";
    print();

    return 0;
}

// TODO implement the sort_pivot method recursively
void sort_pivot(int start, int end) {
    cout << "Start: " << start << " | End: " << end << endl;
    print();
    // Step 1: Identify pivot
    int pivot = array[start];
    int lastGreenI = start;
    // Step 2: From after the pivot, go through the rest of the elements and print every swap
    for(int i = start + 1; i <= end; i++){
        if(array[i] < pivot){
            lastGreenI++;
            if(lastGreenI != i){
                int temp = array[i];
                array[i] = array[lastGreenI];
                array[lastGreenI] = temp;
                print();
            }
        }
    }
    
    // Step 3: Swap the pivot to the last green and print, if applicable
    if(lastGreenI != start){
        int temp = array[start];
        array[start] = array[lastGreenI];
        array[lastGreenI] = temp;
        print();
    }
    // Step 4: Recursive call to the left partition, if applicable
    if(start < lastGreenI - 1){
        cout << "Left Partition of " << pivot << endl;
        sort_pivot(start, lastGreenI - 1);   
    }
    // Step 5: Recursive call to the right partition, if applicable
    if(lastGreenI + 1 < end){
        cout << "Right Partition of " << pivot << endl;
        sort_pivot(lastGreenI + 1, end);
    }
}

void print() {
    cout << "[";
    for (int i = 0; i < n; i++) {
        cout << array[i];
        if (i < n-1) {
            cout << ", ";
        }
    }
    cout << "]" << endl;
}