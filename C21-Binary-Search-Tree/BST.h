#pragma once
#include <iostream>
#include <string>
#include <queue>
#include "Node.h"

template <typename T>
class BST
{
public:
    BST() = default;
    ~BST() { destroy(root); }

    // A BST owns its nodes, so copying would share them (shallow copy).
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    bool insert(const T& value);
    void showTree(std::ostream& out = std::cout) const;
    void levelOrder(std::ostream& out = std::cout) const;

    void preorder();
    void postorder();
    void inorder();

    int  size()  const { return count; }
    bool empty() const { return root == nullptr; }

private:
    Node<T>* root = nullptr;
    int      count = 0;

    void showTree(std::ostream& out, const Node<T>* node, int level) const;
    
    void destroy(Node<T>* node);

    void preorder(Node<T>* node);
    void postorder(Node<T>* node);
    void inorder(Node<T>* node);
};

// ---------------------------------------------------------------------------
// insert: adds value as a new leaf. Returns false if the value is already
// in the tree (duplicates are not allowed).
// ---------------------------------------------------------------------------
template <typename T>
bool BST<T>::insert(const T& value)
{
    Node<T>* parent = nullptr;   // will become the new node's parent
    Node<T>* current = root;

    // Walk down from the root: smaller values go left, larger go right.
    while (current != nullptr) {
        parent = current;
        if (value < current->data)
            current = current->leftChild;
        else if (current->data < value)
            current = current->rightChild;
        else
            return false;         // duplicate: tree unchanged
    }

    // 'parent' is now the last node visited; attach the new leaf below it.
    Node<T>* newNode = new Node<T>(value);
    newNode->parent = parent;

    if (parent == nullptr)
        root = newNode;                    // tree was empty
    else if (value < parent->data)
        parent->leftChild = newNode;
    else
        parent->rightChild = newNode;

    ++count;
    return true;
}

// -----------------------------------------------------------------------------
// Reverse In-Order
// This function visits the right subtree, then the node, then the left subtree. 
// (this is the opposite of In-Order!). That prints them in descending order.
// -----------------------------------------------------------------------------
template <typename T>
void BST<T>::showTree(std::ostream& sout) const
{
    sout << "\nReverse In_Order Traversal (DESC Ordering) \n";
    if (root == nullptr) {
        sout << "(empty tree)\n";
        return;
    }
    showTree(sout, root, 0);
}

template <typename T>
void BST<T>::showTree(std::ostream& sout, const Node<T>* node, int level) const
{
    //Display the tree in REVERSE IN-ORDER (descending sequence)
    if (node == nullptr) return;

    showTree(sout, node->rightChild, level + 1);          // right side on to
    sout << *node << endl;
    showTree(sout, node->leftChild, level + 1);           // left side below
}


// ---------------------------------------------------------------------------
// levelOrder: breadth-first traversal. Prints the tree row by row,
// left to right, one level per line.
// ---------------------------------------------------------------------------
template <typename T>
void BST<T>::levelOrder(std::ostream& sout) const
{
    sout << "\nLevel Order (Row-wise, left to right)\n";
    if (root == nullptr) {
        sout << "(empty tree)\n";
        return;
    }

    std::queue<const Node<T>*> q;
    q.push(root);
    int level = 0;

    while (!q.empty()) {
        // Everything in the queue right now belongs to the same level.
        int nodesInLevel = static_cast<int>(q.size());

        sout << "Level " << level << ": ";
        for (int i = 0; i < nodesInLevel; ++i) {
            const Node<T>* node = q.front();
            q.pop();
            sout << node->data << ' ';

            // Children join the back of the queue: they form the next level.
            if (node->leftChild != nullptr) q.push(node->leftChild);
            if (node->rightChild != nullptr) q.push(node->rightChild);
        }
        sout << '\n';
        ++level;
    }
}



// ---------------------------------------------------------------------------
// destroy: deletes every node (post-order: children before parent).
// ---------------------------------------------------------------------------
template <typename T>
void BST<T>::destroy(Node<T>* node)
{
    if (node == nullptr) return;
    destroy(node->leftChild);
    destroy(node->rightChild);
    delete node;
}

// -----------------------------------------------------------------------------
// Helper functions - calling traditional tree traversal methods
template <typename T>
void BST<T>::preorder() { 
    preorder(root); 
}

template <typename T>
void BST<T>::postorder() {
    postorder(root);
}

template <typename T>
void BST<T>::inorder() {
    inorder(root);
}

// -----------------------------------------------------------------------------
// Preorder Sequence <Root-Left-Right>
template <typename T>
void BST<T>::preorder(Node<T>* ptr)
{
    if (ptr == nullptr) return; 	// base case

    cout << ptr->data << endl;	    // show the root's data value
    preorder(ptr->leftChild);	    // visit the left subtree
    preorder(ptr->rightChild);	    // visit the right subtree

}

// -----------------------------------------------------------------------------
// PostOrder Sequence <Left-Right-Root>
template <typename T>
void BST<T>::postorder(Node<T>* ptr)
{
    if (ptr == nullptr) return; 	// base case

    postorder(ptr->leftChild);	    // visit the left subtree
    postorder(ptr->rightChild);	    // visit the right subtree
    cout << ptr->data << endl;	    // show the root's data value

}

// -----------------------------------------------------------------------------
// Inorder Sequence <Left-Root-Right>
template <typename T>
void BST<T>::inorder(Node<T>* ptr)
{
    if (ptr == nullptr) return; 	// base case

    inorder(ptr->leftChild);	    // visit the left subtree
    cout << ptr->data << endl;	    // show the root's data value
    inorder(ptr->rightChild);	    // visit the right subtree

}