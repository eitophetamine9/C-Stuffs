#include <cstdlib>
#include <iostream>
#include <cmath>
#include "hashtable.hpp"
#include "linkedlist.hpp"
using namespace std;

class HTSepChain : public HashTable {
    // IMPLEMENT ME
    private:
    LinkedList* table;
    int N;
    
    public:
    HTSepChain(int N){
        table = new LinkedList[N];
        this->N = N;
    }
    
    int hash_code(string key){
        long h = 0;
        int a = 5;
        for(int i = 0; i < key.length(); i++){
            h = (h * a) + (int)key[i];
        }
        return (int)h;
    }
    
    int compress(int code){
        int idx = code % N;
        if(idx < 0) idx += N;
        return idx;
    }
    
    int insert(string key){
        int idx = this->hashfn(key);
        if(table[idx].hasVal(key)) throw runtime_error("Already added key " + key);
        
        table[idx].insert(key);
        return table[idx].getSize();
    }
    
    int search(string key){
        int idx = this->hashfn(key);
        if(table[idx].hasVal(key)) return table[idx].getSize();
        return -1;
    }
    
    int remove(string key){
        int idx = this->hashfn(key);
        if(table[idx].remove(key)) return table[idx].getSize();
        return -1;
    }
    
    void print(){
        for(int i = 0; i < N; i++){
            cout << i;
            table[i].print();
            cout << endl;
        }
        cout << endl;
    }
    
};