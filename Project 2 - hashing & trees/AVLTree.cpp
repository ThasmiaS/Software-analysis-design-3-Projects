/*Name: Thasmia Showmir
Course: CS 335
AVL tree implementation of insert, remove and searching functions*/
#include "AVLTree.h"
#include <iostream>

AvlTree::AvlTree() : root_(nullptr) {}

AvlTree::~AvlTree() {
    destroyTree(root_);
}

void AvlTree::destroyTree(AvlNode* node) {
    if (node) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

void AvlTree::insert(const std::string& key, const std::string& value) {
    insert(root_, key, value);
}

void AvlTree::remove(const std::string& key) {
    root_ = remove(root_, key);
}

void AvlTree::printInOrder() {
    printInOrder(root_);
    std::cout << std::endl;
}

void AvlTree::printInOrder(AvlNode* node) {
    if (node) {
        printInOrder(node->left);
        std::cout << "[" <<node->data.first << " : " <<node->data.second << "]";
        printInOrder(node->right);
    }
}

int AvlTree::height(AvlNode* node) {
    return node == nullptr ? -1 : node->height;
}

AvlNode* AvlTree::insert(AvlNode*& node, const std::string& key, const std::string& value) 
{
    //Base case - no node
    if (node == nullptr) 
        return node = new AvlNode(key, value);
    // if less, insert left
    else if (key < node->data.first) 
    {
       insert(node->left,key,value); //recursive call - inserts key
        
        //Rotate after insertions
        //unbalanced if l-r = +2 & it's a left turn
        if (height(node->left) - height(node->right) == 2) 
        {
             
            if (key < node->left->data.first) //inserted left of left
                LL_rotation(node);
            else //inserted left of right
                LR_rotation(node);
        }
    }

    //if more insert right
    else if (node->data.first < key) 
    {
        insert(node->right, key, value);

        if (height(node->right) - height(node->left) == 2) 
        {
            if (node->right->data.first > key)
                RR_rotation(node);
            else
                RL_rotation(node);
        }
    }

    else { // duplicate key - update value only
        node->data.second = value;
    }

    //update height +1
    node->height = std::max(height(node->left), height(node->right)) + 1;
    return node;
}


AvlNode* AvlTree::remove (AvlNode* node, const std::string& key)
{   // base: empty tree
    if(node==nullptr) return node; 
    // recurse left
    if(key<node->data.first) {        
        node->left=remove(node->left,key);
        // check unbalanced
        if (height(node->right) - height(node->left)==2) 
        {
            if(height((node->right)->right)>=height((node->right)->left))
                RR_rotation(node);
            else RL_rotation(node);
        }
    }
    //recurse right
    else if(node->data.first < key) 
    {
        node->right = remove(node->right, key);
        if (height(node->left) - height(node->right)==2) // check unbalanced
        {
            // left subtree too tall
            if(height((node->left)->left) >= height ((node->left)->right))
                LL_rotation(node);
            else LR_rotation(node);
        }
    }

    else 
    { // delete this node
        if((node->left != nullptr) && (node->right != nullptr))//two children
        { 
            // two non - emptysubtrees --> replace this node with the min node in the right subtree (inorder successor)
            node->data = findMin(node->right)->data ;
            node->right = remove(node->right, node->data.first); //delete inorder successor
            if(height(node->left)-height(node->right)==2)
            {
             // unbalanced left subtree too tall
                if(height((node->left)->left)>=height((node->left)->right))
                    LL_rotation(node);
                else LR_rotation(node);
            }
        }
        else //1 or 0 children
        {
            AvlNode* OldNode = node;
            node=(node->left!=nullptr)?node->left:node->right;
            delete OldNode ;
        }
    }
    //update height
    if(nullptr!=node)
        node->height = std::max(height(node->left),height(node->right))+1;
    return node;
}
AvlNode* AvlTree::findMin(AvlNode* start)
{
    if(!start) return nullptr;
    
    while(start->left) start=start->left;

    return start;
}

void AvlTree::LL_rotation(AvlNode*& A) {
    AvlNode* B = A->left;
    A->left = B->right;
    B->right = A;

    A->height = std::max(height(A->left), height(A->right)) + 1;
    B->height = std::max(height(B->left), height(B->right)) + 1;

    A = B;
}

void AvlTree::RR_rotation(AvlNode*& A) {
    AvlNode* B = A->right;
    A->right = B->left;
    B->left = A;

    A->height = std::max(height(A->left), height(A->right)) + 1;
    B->height = std::max(height(B->left), height(B->right)) + 1;

    A = B;
}

void AvlTree::LR_rotation(AvlNode*& A) {
    AvlNode* B = A->left;
    AvlNode* C = B->right;

    B->right = C->left;
    A->left = C->right;
    C->left = B;
    C->right = A;

    A->height = std::max(height(A->left), height(A->right)) + 1;
    B->height = std::max(height(B->left), height(B->right)) + 1;
    C->height = std::max(height(C->left), height(C->right)) + 1;

    A = C;
}

void AvlTree::RL_rotation(AvlNode*& A) {
    AvlNode* B = A->right;
    AvlNode* C = B->left;

    B->left = C->right;
    A->right = C->left;
    C->left = A;
    C->right = B;

    A->height = std::max(height(A->left), height(A->right)) + 1;
    B->height = std::max(height(B->left), height(B->right)) + 1;
    C->height = std::max(height(C->left), height(C->right)) + 1;

    A = C;
}

AvlNode* AvlTree::search(AvlNode* node, const std::string& key) const {
    if (node == nullptr) return node;
    if (key < node->data.first)
        return search(node->left, key);
    else if (key > node-> data.first)
        return search(node->right, key);
    else //found key
        return node;
}

std::string* AvlTree::search(const std::string& key) const{
    AvlNode* target = search(root_, key);
    if (target == nullptr) 
        return nullptr;  // key not found
    return &target->data.second; //ptr to the value
}








