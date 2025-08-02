#include "BST.h"

/**
 * Implement the BST constructor
 */
BST::BST() {
    root = nullptr;
}

/**
 * Implement the BST destructor
 */
BST::~BST() {
    clear();
}

/**
 * Implement size() correctly
 */
unsigned int BST::size() const {
    return numElements; 
}

void inOrderTraversalDelete(BST::Node* node) {
    if (node == nullptr) {
        return;
    }
    inOrderTraversalDelete(node->leftChild);
    inOrderTraversalDelete(node->rightChild);
    delete node;
}

/**
 * Implement clear() correctly without memory leaks
 */
void BST::clear() {
    inOrderTraversalDelete(root);
    root = nullptr;
    numElements = 0;
}


/**
 * Implement insert() correctly
 */
bool BST::insert(int element) {
    if (find(element) == true) {
        return false;
    }
    Node* newNode = new Node(element);
    if (root == nullptr) {
        root = newNode;
        numElements++;
        return true;
    }

    Node* current = root;
    Node* parent = nullptr;
    while (current != nullptr) {
        parent = current;
        if (element < current->data) {
            current = current->leftChild;
        }
        else {
            current = current->rightChild;
        }
    }
    if (element < parent->data) {
        parent->leftChild = newNode;
    }
    else {
        parent->rightChild = newNode;
    }
    newNode->parent = parent;
    numElements++;
    return true;
}

/**
 * Implement find() correctly
 */
bool BST::find(const int & query) const {
    Node* current = root;
    while (current != nullptr) {
        if (current->data == query) {
            return true;
        }
        else if (current->data < query) {
            current = current->rightChild;
        }
        else {
            current = current->leftChild;
        }
    }
    return false;
}

/**
 * Implement the getLeftMostNode() function correctly
 */
BST::Node* BST::getLeftMostNode() {
    Node* current = root;
    if (current == nullptr) {
        return nullptr;
    }
    while (current->leftChild != nullptr) {
        current = current->leftChild;
    }
    return current;
}

/**
 * Implement the BST::Node successor function correctly
 */
BST::Node* BST::Node::successor() {
    Node* current = this;
    if (current->rightChild != nullptr) {
        current = current->rightChild;
        while (current->leftChild != nullptr) {
            current = current->leftChild;
        }
        return current;
    }
    else {
        Node* result = parent;
        while (result != nullptr && current == result->rightChild) {
            current = result;
            result = result->parent;
        }
        return result;
    }
}
