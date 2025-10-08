/*Name: Thasmia Showmir
Course: CS 335
Hash Table implementation with AVL tree & string key+values*/
#include "HashTable.h"
#include <functional>

int HashTable::hashFunction(const std::string &key) const {
    //std::hash<std::string> hashFunc;
    //return hashFunc(key) % numBuckets;
    unsigned long hash = 0;
    for (char ch : key) {
        hash = 31 * hash + ch; // Prime number multiplier (e.g., 31)
    }
    return hash % numBuckets;

}

HashTable::HashTable(int buckets) : numBuckets(buckets) {
    table.resize(numBuckets);
    for (int i = 0; i < numBuckets; ++i) 
        table[i] = new AvlTree();
}

void HashTable::insert(const std::string& key, const std::string& value){
    int index = hashFunction(key);
    table[index]->insert(key, value); //deref + call insert function on that avl tree
}

std::string* HashTable::search(const std::string& key) {
    int index = hashFunction(key); 
    return table[index]-> search(key);
}

void HashTable::remove(const std::string& key) {
    int index = hashFunction(key);
    table[index]-> remove(key);
}

void HashTable::display(){
   for (int i=0; i<numBuckets; i++){
    std::cout << "Bucket " << i << ": ";
    table[i]->printInOrder();
   } 
}



