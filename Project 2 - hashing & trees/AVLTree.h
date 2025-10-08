/*Name: Thasmia Showmir
Course: CS 335
AVL tree interface*/

#ifndef AVL_TREE_H
#define AVL_TREE_H
#include <utility>
#include <string>

struct AvlNode 
{
    std::pair<std::string, std::string> data;
    AvlNode* left;
    AvlNode* right;
    int height;

    AvlNode(const std::string& key, const std::string& value)
        : data(key, value), left(nullptr), right(nullptr), height(0) {}
};


class AvlTree {
private:
    AvlNode* root_;

    AvlNode* insert(AvlNode*& node, const std::string& key, const std::string& value);
    AvlNode* remove(AvlNode* node, const std::string& key);
    AvlNode* search(AvlNode* node, const std::string& key) const;
    void printInOrder(AvlNode* node);
    void destroyTree(AvlNode* node);

    // AVL helpers
    int height(AvlNode* node);
    void LL_rotation(AvlNode*& A);
    void RR_rotation(AvlNode*& A);
    void LR_rotation(AvlNode*& A);
    void RL_rotation(AvlNode*& A);

public:
    AvlTree();
    ~AvlTree();

    void insert(const std::string& key, const std::string& value);
    void remove(const std::string& key);
    void printInOrder();
    AvlNode* findMin(AvlNode* start);
    std::string* search(const std::string& key) const;
};

#endif