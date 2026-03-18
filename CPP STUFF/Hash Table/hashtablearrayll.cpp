#include <iostream>

const int TABLE_SIZE = 10;

// Hash table class using separate chaining with linked lists
class HashTable {
private:
    // Node structure for the linked list
    struct Node {
        int value;
        Node* next;
        Node(int val) : value(val), next(nullptr) {}
    };

    // Array of head pointers (each bucket is a linked list)
    Node* table[TABLE_SIZE];

    // Hash function
    int hash(int key) const {
        return key % TABLE_SIZE;
    }

public:
    // Constructor: initialize all buckets to nullptr
    HashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            table[i] = nullptr;
        }
    }

    // Destructor: free all dynamically allocated nodes
    ~HashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            Node* current = table[i];
            while (current != nullptr) {
                Node* toDelete = current;
                current = current->next;
                delete toDelete;
            }
            table[i] = nullptr; // optional
        }
    }

    // Insert a key (always at the beginning of the list)
    void insert(int key) {
        int index = hash(key);
        Node* newNode = new Node(key);
        newNode->next = table[index];
        table[index] = newNode;
    }

    // Search for a key; return true if found, false otherwise
    bool search(int key) const {
        int index = hash(key);
        Node* current = table[index];
        while (current != nullptr) {
            if (current->value == key) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    // Delete a key if it exists
    void remove(int key) {
        int index = hash(key);
        Node* current = table[index];
        Node* prev = nullptr;

        while (current != nullptr) {
            if (current->value == key) {
                // Found the node to delete
                if (prev == nullptr) {
                    // Node is at the head
                    table[index] = current->next;
                } else {
                    prev->next = current->next;
                }
                delete current;
                std::cout << "Deleted: " << key << std::endl;
                return;
            }
            prev = current;
            current = current->next;
        }
        std::cout << "Key not found: " << key << std::endl;
    }

    // Display the entire hash table
    void display() const {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            std::cout << "Bucket " << i << ": ";
            Node* current = table[i];
            while (current != nullptr) {
                std::cout << current->value << " ";
                current = current->next;
            }
            std::cout << std::endl;
        }
    }
};

// Example usage
int main() {
    HashTable ht;

    ht.insert(15);
    ht.insert(25);
    ht.insert(35);
    ht.insert(5);
    ht.insert(7);
    ht.display();

    std::cout << "Search 25: " << (ht.search(25) ? "Found" : "Not found") << std::endl;
    std::cout << "Search 99: " << (ht.search(99) ? "Found" : "Not found") << std::endl;

    ht.remove(25);
    ht.remove(99);
    ht.display();

    return 0;
}