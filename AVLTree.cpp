#include "AVLTree.h"

// Constructor initializes the tree with a null root and zero node count
AVLTree::AVLTree() : root(nullptr), nodeCount(0) {}

// Destructor calls destroyTree to delete all nodes and free memory
AVLTree::~AVLTree() {
    destroyTree(root);
}

// Public insert method that increases the node count
void AVLTree::insert(int key) {
    root = insert(root, key);
    nodeCount++;
}

// Public remove method that decreases the node count if the key is found
void AVLTree::remove(int key) {
    if (find(key)) {
        root = remove(root, key);
        nodeCount--;
    }
}

// Public find method to check if a key exists in the tree
bool AVLTree::find(int key) const {
    Node* current = root;
    while (current != nullptr) {
        if (key < current->key) {
            current = current->left;
        } else if (key > current->key) {
            current = current->right;
        } else {
            return true;
        }
    }
    return false;
}

// Public method to print the tree
void AVLTree::printTree() const {
    printTree(root, 0);
}

// Public method to get the number of nodes in the tree
int AVLTree::size() const {
    return nodeCount;
}

// Public method to find the minimum key in the tree
int AVLTree::findMin() const {
    if (root == nullptr) {
        throw std::runtime_error("Tree is empty");
    }
    Node* minNode = findMinNode(root);
    return minNode->key;
}

// Private method to insert a node and balance the tree
Node* AVLTree::insert(Node* node, int key) {
    if (node == nullptr) {
        return new Node(key);
    }
    if (key < node->key) {
        node->left = insert(node->left, key);
    } else if (key > node->key) {
        node->right = insert(node->right, key);
    } else {
        return node; // Duplicate keys are not allowed
    }
    return balance(node);
}

// Private method to remove a node and balance the tree
Node* AVLTree::remove(Node* node, int key) {
    if (node == nullptr) {
        return nullptr;
    }
    if (key < node->key) {
        node->left = remove(node->left, key);
    } else if (key > node->key) {
        node->right = remove(node->right, key);
    } else {
        Node* left = node->left;
        Node* right = node->right;
        delete node;
        if (right == nullptr) {
            return left;
        }
        Node* min = findMinNode(right);
        min->right = removeMin(right);
        min->left = left;
        return balance(min);
    }
    return balance(node);
}

// Private helper method to find the minimum node in a subtree
Node* AVLTree::findMinNode(Node* node) const {
    while (node->left != nullptr) {
        node = node->left;
    }
    return node;
}

// Private helper method to remove the minimum node in a subtree
Node* AVLTree::removeMin(Node* node) {
    if (node->left == nullptr) {
        return node->right;
    }
    node->left = removeMin(node->left);
    return balance(node);
}

// Private method to perform a left rotation for balancing the tree
Node* AVLTree::rotateLeft(Node* node) {
    Node* rightChild = node->right;
    node->right = rightChild->left;
    rightChild->left = node;
    updateHeight(node);
    updateHeight(rightChild);
    return rightChild;
}

// Private method to perform a right rotation for balancing the tree
Node* AVLTree::rotateRight(Node* node) {
    Node* leftChild = node->left;
    node->left = leftChild->right;
    leftChild->right = node;
    updateHeight(node);
    updateHeight(leftChild);
    return leftChild;
}

// Private method to balance the tree by performing necessary rotations
Node* AVLTree::balance(Node* node) {
    updateHeight(node);
    if (balanceFactor(node) == 2) {
        if (balanceFactor(node->right) < 0) {
            node->right = rotateRight(node->right);
        }
        return rotateLeft(node);
    }
    if (balanceFactor(node) == -2) {
        if (balanceFactor(node->left) > 0) {
            node->left = rotateLeft(node->left);
        }
        return rotateRight(node);
    }
    return node;
}

// Private method to get the height of a node
int AVLTree::height(Node* node) const {
    return node ? node->height : 0;
}

// Private method to get the balance factor of a node
int AVLTree::balanceFactor(Node* node) const {
    return height(node->right) - height(node->left);
}

// Private method to update the height of a node
void AVLTree::updateHeight(Node* node) {
    node->height = std::max(height(node->left), height(node->right)) + 1;
}

// Private method to print the tree with indentation for better visualization
void AVLTree::printTree(Node* node, int indent) const {
    if (node != nullptr) {
        if (node->right) {
            printTree(node->right, indent + 4);
        }
        if (indent) {
            std::cout << std::string(indent, ' ');
        }
        std::cout << node->key << "\n";
        if (node->left) {
            printTree(node->left, indent + 4);
        }
    }
}

// Private method to destroy the tree and free memory
void AVLTree::destroyTree(Node* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}