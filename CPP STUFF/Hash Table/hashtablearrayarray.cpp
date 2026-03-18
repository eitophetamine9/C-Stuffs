 
#include <iostream>

#define TABLE_SIZE 10
#define BUCKET_CAPACITY 5

typedef struct {
    int values[BUCKET_CAPACITY];
    int size;
} Bucket;

Bucket table[TABLE_SIZE];

// Hash function
int hash(int key) {
    return key % TABLE_SIZE;
}

// Insert
void insert(int key) {
    int index = hash(key);

    if (table[index].size == BUCKET_CAPACITY) {
        printf("Bucket full at index %d\n", index);
        return;
    }

    table[index].values[table[index].size] = key;
    table[index].size++;
}

// Search
int search(int key) {
    int index = hash(key);

    for (int i = 0; i < table[index].size; i++) {
        if (table[index].values[i] == key) {
            return 1; // found
        }
    }
    return 0; // not found
}

// Delete (with shifting)
void deleteKey(int key) {
    int index = hash(key);

    for (int i = 0; i < table[index].size; i++) {
        if (table[index].values[i] == key) {

            // Shift elements left
            for (int j = i; j < table[index].size - 1; j++) {
                table[index].values[j] = table[index].values[j + 1];
            }

            table[index].size--;
            printf("Deleted: %d\n", key);
            return;
        }
    }

    printf("Key not found: %d\n", key);
}

// Display
void display() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        printf("Bucket %d: ", i);

        for (int j = 0; j < table[i].size; j++) {
            printf("%d ", table[i].values[j]);
        }

        printf("\n");
    }
}