#include <cstdlib>
#include <iostream>
#include "hashtable.hpp"
#include <stdexcept>

using namespace std;

template <typename K>
class HTLinear : public HashTable<K> {
    // IMPLEMENT ME
    private:
    K* table;
    int count;
    int N;
    
    public:
    HTLinear<K>(int N) {
        this->N = N;
        this->table = (int*) calloc (this->N, sizeof(int));
        count = 0;
    }
    
    int hash_code(K key){
        hash<K> hasher;
        return hasher(key);
    }
    
    int compress(int code){
        int a = 59; 
        int b = 17; 
        int p = 509;
        return ((a * code + b) % p) % this->N;
    }
    
    int insert(K key){
        if(count >= this->N) throw logic_error("Table already full");
        
        if(search(key) >= 0) throw logic_error("Already added key " + to_string(key));
        
        int hash = this->hashfn(key);
        int ctr = 0;
        while(true){
            ctr++;
            if(this->table[hash] <= 0){
                this->table[hash] = key;
                count++;
                return ctr-1;
            }
            hash = (hash + 1) % this->N;
        }
    }
    
    int search(K key){
        int hash = this->hashfn(key);
        int orig_hash = this->hashfn(key);
        int ctr = 0;
        while(true){
            ctr++;
            if(this->table[hash] == key){
                return ctr - 1;
            } else if(this->table[hash] == 0){
                return -1;
            }
            hash = (hash + 1) % this->N;
            
            if(hash == orig_hash) return -1;
        }
    }
    
    int remove(K key){
        int ind = search(key);
        if(ind == -1) return -1;
        
        int i = (ind + this->hashfn(key)) % this->N;
        table[i] = -1;
        if(table[(i+1) % N ] == 0){
            for(int j = i; table[j] != -1; j--){
                table[j] = 0;
                if(j == 0) {
                    j = N;
                }
            }
        }
        count--;
        return ind;
    }
    
    void print(){
        for(int i = 0; i <= N - 1; i++){
            cout << i << "\t";
        }
        cout << "\n";
        
        for(int i = 0; i < N; i++){
            cout << (table[i] == -1 ? 0 : table[i]) << "\t";
        }
        cout << "\n";
    }
    
};