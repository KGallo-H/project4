//-------------------------------------------
// Khalid Weeks
// Project 4
// 
// This project contains functions that allow the creation of an AVL tree and functions that return information from
// the AVL tree.
//
//  Known problems:
//  I was not able to implement rotations into my program, so this program only creates a binary search tree.
//
//
//
//-------------------------------------------





#include "AVLtree.h"

// ---------------------
// Constructor : creates an AVL tree with no nodes or a root
// Returns: none
// Parameters: none
// ----------------------
AVLTree::AVLTree(){
    root = nullptr;
    numElts = 0;
}

// -----------------------
// Destructor:  Calls a recursive destruction function
// Returns: none
// Parameters: none
// -----------------------
AVLTree::~AVLTree(){
    // A call to a helper method and passes the root of the tree
    // root is set to NULL and numElts to zero
    AVLTreeDestructorHelper(root);
    root = NULL;
    numElts = 0;
}

// -------------------------------
// AVLTreeDestructorHelper:  Destroys all items in the AVL tree and release the memory associated with the AVL tree.
// Returns: none
// Parameters: Node (AVLTreeNode) - root node of the tree
// -------------------------------
void AVLTree::AVLTreeDestructorHelper(AVLTreeNode* Node){
    // If the node is NULL return
    if(Node == NULL){
        return;
    }
    // Call the destructor on the left and right nodes of the current node
    // then delete the current node
    AVLTreeDestructorHelper(Node->left);
    AVLTreeDestructorHelper(Node->right);
    delete Node;
}

// ------------------------------
// AVLTree copy constructor: creates a deep copy of the AVL tree.
// Returns: none
// Parameters: a (const AVLTree& a) - AVL tree to be copied.
// -------------------------------
AVLTree::AVLTree(const AVLTree& a){

    // If the root of the passed tree is not NULL
    // the root of this tree is a new node with the data from a.root copied into it.
    // The root of this tree and the other tree is passed to another function and the numElts is set to
    // the numElts of the other tree
    if(a.root != NULL){
        root = new AVLTreeNode(a.root->key, a.root->value, a.root->leftHeight, a.root->rightHeight, NULL);
        AVLTreeCopyConstructorHelper(root, a.root);
    }
    numElts = a.numElts;
}

// -----------------------
// operator=: The current sequence is released and replaced by a (deep) copy of sequence (seq).
// Returns: A reference to the copied sequence is returned.
// Parameters: a (const AVLTree&) 
// ----------------------
AVLTree& AVLTree::operator=(const AVLTree& a){
    // Calls the destructor on this AVL tree, sets root to NULL, and sets numElts to zero.
    AVLTreeDestructorHelper(root);
    root = NULL;
    numElts = 0;

    // The root of this tree is a new node with the data from a.root copied into it.
    // The root of this tree and the other tree is passed to another function and the numElts is set to
    // the numElts of the other tree.
    // The address to this AVL tree is returned.
    if(a.root != NULL){
        root = new AVLTreeNode(a.root->key, a.root->value, a.root->leftHeight, a.root->rightHeight, NULL);
        AVLTreeCopyConstructorHelper(root, a.root);
    }
    numElts = a.numElts;
    return (*this);
}

// ---------------------------
// Copy constructor helper : copies individual nodes from another tree into new nodes for this tree
// Returns: none
// Parameters: node (AVLTreeNode) - root node of this tree
//             otherNode (AVLTreeNode) - root of the tree being copied
// ---------------------------
void AVLTree::AVLTreeCopyConstructorHelper(AVLTreeNode* Node, AVLTreeNode * otherNode){
    
    // If the node from the other tree is NULL, then return
    if(otherNode == NULL){
        return;
    }

    // If the node from the other tree's left node is not NULL, then
    // the left node of this tree's node is a new node with the data from the other node passed to it
    if(otherNode->left != NULL){

        Node->left = new AVLTreeNode(otherNode->key, otherNode->value, otherNode->leftHeight, otherNode->rightHeight, otherNode);
        AVLTreeCopyConstructorHelper(Node->left, otherNode->left);
    }

    // If the node from the other tree's right node is not NULL, then
    // the right node of this tree's node is a new node with the data from the other node passed to it

    if(otherNode->right != NULL){

        Node->right = new AVLTreeNode(otherNode->key, otherNode->value, otherNode->leftHeight, otherNode->rightHeight, otherNode);
        AVLTreeCopyConstructorHelper(Node->right, otherNode->right);
    }

}


// --------------------------------------
// Insert: inserts a node with a key and value
// Returns: true if insertion if is completed or false if a node has a key that matches the input key
// Parameters: newKey (int) - key of the new node
//             newValue (string) - value of the new node
// -------------------------------------- 
bool AVLTree::insert(int newKey, string newValue){

    // Local variables
    AVLTreeNode *newNode = new AVLTreeNode(newKey, newValue); // new node with the newKey and newValue passed to it
    AVLTreeNode *current = root; // Node pointer to first node of the tree
    AVLTreeNode *parent = NULL; // Trailing Node to identify the inserted node's previous node
    
    // If the tree is empty, then the root is the new node, the number of elements increases, and true is returned
    if(root == nullptr){
        root = newNode;
        numElts++;
        return true;
    }
    else{
        // Else while the current node is not NULL, then if the current key matches any key, return false.
        while(current != NULL){
            if(current->key == newKey){
                return false;
            }
            
            // If the new key is less than the key of the current node then
            // parent becomes the current node and its left height is increased.
            // Current becomes its left child and the level of the new node is increased
            if(newKey < current->key){
                parent = current;
                parent->leftHeight++;
                current = current->left;
                newNode->level++;
            }
            else{
                // Else the parent becomes current and has its right height increased.
                // Current becomes its right child and has its level increased.
                parent = current;
                parent->rightHeight++;
                current = current->right;
                newNode->level++;
            }
        }
    }
    // If the key of the new node is less than the parent's key
    // then the new node becomes the parent's left child and the
    // parent becomes the new node's previous node.
    if(newKey < parent->key){
        parent->left = newNode;
        newNode->prev = parent;

    }
    else{
        // Else the parent's right node becomes the new node and the new node's previous node becomes the parent.
        parent->right = newNode;
        newNode->prev = parent;
    }
    // Number of elements is increased and true is returned
    numElts++;
    return true;
    
}


// --------------------------------
// getBalance: Calculates the balance of a node to determine what kind of rotation needs to be done.
// Returns: The balance of the node passed to it.
// Parameters: current (AVLTreeNode) - the node that will have its balance calculated
// --------------------------------
int AVLTree::getBalance(AVLTreeNode* current){
    // If current is NULL, return zero
    // else return the difference of the current node's right and left height
    if(current == NULL){
        return 0;
    }
    return (current->rightHeight) - (current->leftHeight);
}

// ---------------------------------
// Find: calls a recursive helper function to find a node
// Returns: true or false if the node was found
// Parameters: key (int) - the key being searched for
//             value (string&) - the string that will have its value changed
// ----------------------------------
bool AVLTree::find(int key, string& value){
    // boolean found is equal to a call to another function
    // then found is returned
    bool found = findHelper(key, value, root);
    return found;
}

//-----------------------------------
// findHelper: recursively searches the tree for a node with the matching key and retrieves the value
// Returns: true if the node was found or false if the node was not in the tree
// Parameters: key (int) - the key being searched for
//             value (string&) - the address of the string that will be changed
//             current (AVLTreeNode) - The root node in the first iteration and then the left and right subtree after
//             each recursive call
//-----------------------------------
bool AVLTree::findHelper(int key, string& value, AVLTreeNode* current){
    // If the current node is NULL, then return false
    if(current == NULL){
        return false;
    }
    // else if the current node's key is equal to the passed key
    // then value is set the current node's value and true is returned
    else if(current->key == key){
        value = current->value;
        return true;
    }
    // else if the current node's key is greater than the passed key, then a recursive call is made to
    // the left node of the current node
    else if(current->key > key){
        bool leftKey = findHelper(key, value, current->left);
        return leftKey;
    }
    // else a recursive call to the right node of the current node is made
    else{
        bool rightKey = findHelper(key, value, current->right);
        return rightKey;
    }
}

// ------------------------------------
// getHeight: calls a recursive helper function
// Returns: the height of the AVL tree
// Parameters: none
// ------------------------------------
int AVLTree::getHeight(){
    // height is equal to a call to another function that returns an int
    // return height
    int height = heightHelper(root);
    return height;
}

// ----------------------------------
// heightHelper: calculates the height of the AVL tree
// Returns: the height of the AVL tree
// Parameters: current (AVLTreeNode) - the root and, after recursive calls, its subtrees
int AVLTree::heightHelper(AVLTreeNode* current){
    // Local variable
    int height = 0; // Stores the total height of the AVL tree

    // If current is not NULL, then the left height recursively calls on the current node's left node
    // and the right height integer recursively calls on the current node's right node.
    // The max height is the greater of the two numbers and height is set to the max height plus one.
    // Return height
    if(current != NULL){

        int leftHeight = heightHelper(current->left);

        int rightHeight = heightHelper(current->right);

        int maxHeight = max(leftHeight, rightHeight);

        height = maxHeight + 1;
    }
    return height;
}

// ---------------------------
// getSize: returns the size of the AVL tree
// Returns: the size of the AVL tree
// Parameters: none
// --------------------------- 
int AVLTree::getSize(){
    return numElts; // Return the number of elements in the tree
}

// ------------------------------------
// findRange: calls a recursive function to place all values in nodes with keys in between the low key and high key into a vector
// Returns: A vector of values between the low key and high key.
// Parameters: lowKey (int) - The number that a key cannot be less than
//             highKey (int) - The number that a key cannot be greater than
// -----------------------------------
vector<string> AVLTree::findRange(int lowKey, int highKey){
    // Local variable
    vector<string> vect; // vector that stores the values of nodes with keys equal to and between the high and low keys

    // vect is set to a call to another function that has root, vect, the high key, and the low key passed to it.
    vect = findRangeHelper(root, vect, lowKey, highKey);

    // return the vector
    return vect;
}

// ---------------------------------
// findRangeHelper: Places the values contained in nodes that have a key less than the lowKey and greater than the highKey into a function
// Returns: A vector of values between the low key and high key.
// Parameters: node (AVLTreeNode) - The node being searched
//             vect (vector<string>) - vector that will have values added to it
//             lowKey (int) - The number that a key cannot be less than
//             highKey (int) - The number that a key cannot be greater than
// ---------------------------------
vector<string> AVLTree::findRangeHelper(AVLTreeNode* node, vector<string> vect, int lowKey, int highKey){

    // If the node is NULL or the node's key is less than the low key or greater than the high key
    // then return vect.
    if(node == NULL || node->key < lowKey || node->key > highKey){
        return vect;
    }
    
    // vect is set to a recursive call that is passed the node's left node, vect, and the low and high key
    vect = findRangeHelper(node->left, vect, lowKey, highKey);

    // The vector has the node's value is added to the vector
    vect.push_back(node->value);

    // A recursive call on the right subtree is made using the previous values and the node's right node
    vect = findRangeHelper(node->right, vect, lowKey, highKey);

    // vect is returned
    return vect;

}


// ------------------------------------------
// operator<<: calls a recursive function to print the AVL tree
// returns: os (ostream&)
// Parameters: os (ostream&) - output stream
//              me (AVLTree&) - AVL tree to be printed out
// ------------------------------------------
ostream& operator<<(ostream& os, const AVLTree& me){
    // A print function is passed an ostream and the root of the AVL tree being printed.
    me.print(os, me.root);

    // return the output stream
    return os;
}


// -------------------------------------------
// print: prints out the AVL tree in a right child first inorder manner
// Returns: none
// Parameters: os (ostream&) - output stream
//             current (AVLTreeNode) - The nodes that will be printed out recursively
// ----------------------------------------
void AVLTree::print(ostream& os, AVLTreeNode* current) const{
    
    // If the current node is NULL, return
    if(current == NULL){
        return;
    }

    // Recursive call on the current node's right child
    print(os, current->right);
    
    // If the current node's level is greater is zero
    // then a for loop prints empty space equal to the level the node is on
    if(current->level != 0){

            for(int i=0; i<current->level; i++){
                os << "        ";
            }
            // Current has its key and value printed out
            os << current->key << ", " << current->value << endl;
        }
        else{
            // else the node is just printed
            os << current->key << ", " << current->value << endl;
        }

    
    // Reecursive call on the current node's left node
    print(os,current->left);
    
}