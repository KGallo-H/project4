// FILE: AVLTree.h
// CLASS PROVIDED: AVLTree
//
// CONSTRUCTORS for the AVL Tree class:
//	AVLTree()
//      Postcondition: Creates an AVL tree with a NULL root node and 0 nodes.
//
//  AVLTree(const AVLTree& a);
//      Postcondition: creates a deep copy of the AVL tree a.
//
// DESTRUCTOR for the AVLTree class
//		Postcondition: Destroys all items in the AVL tree and release the memory associated with the AVL tree.
//
// INFORMATIONAL / ACCESSOR MEMBER FUNCTIONS for the AVL tree class:
//   int getSize() 
//     Postcondition: The return value is the number of nodes in the AVL tree.
//
//   int getHeight()   
//     Postcondition: Calls a recursive function to find tree height.
//
//   int heightHelper(AVLTreeNode* current)
//     Postcondition: Returns the height of the AVL tree.
//
//   int getBalance(AVLTreeNode* current)
//     Postcondition: The balance of an individual AVL tree node is returned. 
//
//   bool find(int key, string& value);
//      Postcondition: Calls a recursive helper function.
//
//   bool findHelper(int key, string& value, AVLTreeNode* current);
//      Precondition: A node is in the AVL tree with the matching key
//      Postcondition: The data stored in value is changed to the data stored in the AVL tree node.
//
//   vector<string> findRange(int lowKey, int highKey);
//      Postcondition: calls a recursive helper function to get a vector of nodes.
//
//   vector<string> findRangeHelper(AVLTreeNode* node, vector<string> vect, int lowKey, int highKey);
//      Postcondition: A vector containing the values of nodes that matched or were inbetween the keys is returned
//   
//
// MUTATOR MEMBER FUNCTIONS for the AVL tree class:
//	
//   bool insert(int key, string value);
//      Precondition : A node in the tree does not have a matching key
//      Postcondtion: A new node with the key and value is placed inside the AVL tree
//
//   void singleRightRotate(AVLTree*& current);
//      Precondition: The AVL tree is unbalanced
//      Postcondition: A problem node is rotated to the right to rebalance the tree.
//	
//    void singleLeftRotate(AVLTree*& current);
//      Precondition: The AVL tree is unbalanced
//      Postcondition: A problem node is rotated to the left to rebalance the tree.
//
// I/O MEMBER FUNCTION
//	ostream& operator<< ( ostream& os, const AVLTree& a )
//		Postcondition: The updated ostream object is returned.
//






#pragma once

#include <iostream>
#include <exception>
#include <vector>

using namespace std;

class AVLTree{
private:

    int numElts; // number of elements in the AVL tree

    class AVLTreeNode{
    public:
        int key;
        string value;
        AVLTreeNode *left;
        AVLTreeNode *right;
        AVLTreeNode *prev;
        int leftHeight;
        int rightHeight;
        int level;

        AVLTreeNode(int newKey, string newValue){
            key = newKey;
            value = newValue;
            left = nullptr;
            right = nullptr;
            prev = nullptr;
            leftHeight = 0;
            rightHeight = 0;
            level = 0;
            
            
        }


        AVLTreeNode(){
            key = 0;
            value = nullptr;
            left = nullptr;
            right = nullptr;
            prev = nullptr;
            leftHeight = 0;
            rightHeight = 0;
            
        }

        AVLTreeNode(int newKey, string newValue, AVLTreeNode *leftNode, AVLTreeNode *rightNode, AVLTreeNode *prevNode, int newLeftHeight, int newRightHeight){
            key = newKey;
            value = newValue;
            left = leftNode;
            right = rightNode;
            prev = prevNode;
            leftHeight = newLeftHeight;
            rightHeight = rightHeight;
            
        }

        AVLTreeNode(int newKey, string newValue, int newLeftHeight, int newRightHeight, AVLTreeNode *prevNode){
            key = newKey;
            value = newValue;
            left = nullptr;
            right = nullptr;
            prev = prevNode;
            leftHeight = newLeftHeight;
            rightHeight = newRightHeight;
            
        }
    
    };

public:
    AVLTreeNode *root; // Tree's root node

    int getHeight(); // Returns height of the tree

    int heightHelper(AVLTreeNode* current); // Calculates the height of the tree

    int getSize(); // returns size of the tree

    void singleRightRotate(AVLTree*& current); // performs a single right rotation

    void singleLeftRotate(AVLTree*& current); // performs a single left rotation


    bool find(int key, string& value); // changes the data stored in value to another value

    bool findHelper(int key, string& value, AVLTreeNode* current); // searches through the tree for a matching key and changes the data stored in value

    vector<string> findRange(int lowKey, int highKey); // Returns a vector with the values of nodes that are equal to or inbetween the low and high key

    vector<string> findRangeHelper(AVLTreeNode* node, vector<string> vect, int lowKey, int highKey); // Moves through the tree and adds values to the vector

    friend ostream& operator<<(ostream& os, const AVLTree& me); // Overiddes the << and prints the AVL tree

    void print(ostream& os, AVLTreeNode* current) const; // Prints the AVL tree

    AVLTree(); // Constructor

    AVLTree(const AVLTree& a); // Copy constructor

    ~AVLTree(); // Destructor

    AVLTree& operator=(const AVLTree& a); // sets an AVL tree equal to another

    void AVLTreeDestructorHelper(AVLTreeNode* Node); // Deletes the nodes in the tree and frees the associated memory

    void AVLTreeCopyConstructorHelper(AVLTreeNode *Node, AVLTreeNode *otherNode); // Copies the contents of a node into another

    // Returns a vector with the values of nodes that are equal to or inbetween the low and high key
    vector<string> findRangeHelper(AVLTreeNode node, vector<string> vect, int lowKey, int highKey);  

    bool insert(int key, string value); // inserts a new node containing the key and value into the tree

    int getBalance(AVLTreeNode* current); // returns the balance factor of a particular node


    
};