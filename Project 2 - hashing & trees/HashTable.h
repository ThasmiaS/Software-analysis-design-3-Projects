/*Name: Thasmia Showmir
Course: CS 335
Hash table interface*/
#pragma once
#include "AVLTree.h"
#include <iostream>
#include <string>
#include <vector>
#include <utility>

class HashTable {
private:
    //Bucket is pointer to AVL tree w each node with key value pair each
    std::vector <AvlTree*> table; //each table value points to an avl tree/bucket
    int numBuckets;
    //Hashfunction - 1st turn str to int
    int hashFunction(const std::string &key) const;
public:
    //Parameterized constructor
    HashTable(int buckets);

    void insert(const std::string& key, const std::string& value);

    std::string* search(const std::string& key);

    void remove(const std::string& key);

    void display();
};