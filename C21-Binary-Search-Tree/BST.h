#pragma once
#include <iostream>
#include <string>
#include <queue>
#include "Node.h"
using namespace std;

// -------------------------------------------------------------------------
// Unbalanced Binary Search Tree - single-file ("inline") version.
// Every member function is defined inside the class body.
// This version illustrates: insertion, traversal, and 
// removal of nodes (Hibbard's method).
// -------------------------------------------------------------------------
template <typename T>
class BST
{
public:
    BST() = default;
    ~BST() { destroy(root); }

    // A BST owns its nodes, so copying would share them (shallow copy).
    // "= delete" (since C++11) turns any attempt to copy into a compile error.
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    int  size()  const { return count; }
    bool empty() const { return root == nullptr; }

    // -------------------------------------------------------------------------
    // insert: adds value as a new leaf. Returns false if the value is already
    // in the tree (duplicates are not allowed).
    // -------------------------------------------------------------------------
    bool insert(const T& value)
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

    // -------------------------------------------------------------------------
    // remove (Hibbard deletion): deletes value from the tree.
    // Returns false if value is not in the tree.
    // -------------------------------------------------------------------------
    bool remove(const T& value)
    {
        Node<T>* node = findNode(value);
        if (node == nullptr)
            return false;                         // nothing to delete

        bool hasLeft = (node->leftChild != nullptr);
        bool hasRight = (node->rightChild != nullptr);

        if (!hasLeft && !hasRight) {
            removeLeaf(node);                     // Case 1: no children
        }
        else if (!hasLeft || !hasRight) {
            removeOneChild(node);                 // Case 2: exactly one child
        }
        else {
            removeTwoChildren(node);              // Case 3: two children
        }

        --count;
        return true;
    }

    // -------------------------------------------------------------------------
    // Reverse In-Order
    // This function visits the right subtree, then the node, then the left
    // subtree (the opposite of In-Order!). That prints them in descending order.
    // -------------------------------------------------------------------------
    void showTree() const
    {
        cout << "\nReverse In_Order Traversal (DESC Ordering) \n";
        if (root == nullptr) {
            cout << "(empty tree)\n";
            return;
        }
        showTree(root, 0);
    }

    // -------------------------------------------------------------------------
    // levelOrder: breadth-first traversal. Prints the tree row by row,
    // left to right, one level per line.
    // -------------------------------------------------------------------------
    void levelOrder() const
    {
        cout << "\nLevel Order (Row-wise, left to right)\n";
        if (root == nullptr) {
            cout << "(empty tree)\n";
            return;
        }

        queue<const Node<T>*> q;
        q.push(root);
        int level = 0;

        while (!q.empty()) {
            // Everything in the queue right now belongs to the same level.
            int nodesInLevel = static_cast<int>(q.size());

            cout << "Level " << level << ": ";
            for (int i = 0; i < nodesInLevel; ++i) {
                const Node<T>* node = q.front();
                q.pop();
                cout << node->data << ' ';

                // Children join the back of the queue: they form the next level.
                if (node->leftChild != nullptr) q.push(node->leftChild);
                if (node->rightChild != nullptr) q.push(node->rightChild);
            }
            cout << '\n';
            ++level;
        }
    }

    // -------------------------------------------------------------------------
    // Helper functions - calling traditional tree traversal methods
    // -------------------------------------------------------------------------
    void preorder()     { preorder(root); }
    void postorder()    { postorder(root); }
    void inorder()      { inorder(root); }

    int  countDescendants() { return countDescendants(root); }
    int  nodeHeight()       { return nodeHeight(root); }


private:
    Node<T>* root = nullptr;
    int      count = 0;

    // -------------------------------------------------------------------------
    // showTree helper: REVERSE IN-ORDER (descending sequence)
    // -------------------------------------------------------------------------
    void showTree(const Node<T>* node, int level) const
    {
        if (node == nullptr) return;

        showTree(node->rightChild, level + 1);          // right side on top
        //cout << *node << endl;
        cout << std::string(6 * level, ' ') << node->data << endl;
        showTree(node->leftChild, level + 1);           // left side below
    }

    // -------------------------------------------------------------------------
    // destroy: deletes every node (post-order: children before parent).
    // -------------------------------------------------------------------------
    void destroy(Node<T>* node)
    {
        if (node == nullptr) return;
        destroy(node->leftChild);
        destroy(node->rightChild);
        delete node;
    }

    // -------------------------------------------------------------------------
    // Preorder Sequence <Root-Left-Right>
    // -------------------------------------------------------------------------
    void preorder(Node<T>* ptr)
    {
        if (ptr == nullptr) return;         // base case

        cout << ptr->data << endl; // show the root's data value
        preorder(ptr->leftChild);           // visit the left subtree
        preorder(ptr->rightChild);          // visit the right subtree
    }

    // -------------------------------------------------------------------------
    // PostOrder Sequence <Left-Right-Root>
    // -------------------------------------------------------------------------
    void postorder(Node<T>* ptr)
    {
        if (ptr == nullptr) return;         // base case

        postorder(ptr->leftChild);          // visit the left subtree
        postorder(ptr->rightChild);         // visit the right subtree
        cout << ptr->data << endl; // show the root's data value
    }

    // -------------------------------------------------------------------------
    // Inorder Sequence <Left-Root-Right>
    // -------------------------------------------------------------------------
    void inorder(Node<T>* ptr)
    {
        if (ptr == nullptr) return;         // base case

        inorder(ptr->leftChild);            // visit the left subtree
        cout << ptr->data << endl; // show the root's data value
        inorder(ptr->rightChild);           // visit the right subtree
    }

    // -------------------------------------------------------------------------
    // findNode: returns a pointer to the node holding value, or nullptr.
    // Same walk as insert: smaller goes left, larger goes right.
    // -------------------------------------------------------------------------
    Node<T>* findNode(const T& value) const
    {
        Node<T>* current = root;
        while (current != nullptr) {
            if (value < current->data)
                current = current->leftChild;
            else if (current->data < value)
                current = current->rightChild;
            else
                return current;       // found
        }
        return nullptr;               // not in the tree
    }

    // =========================================================================
    // Hibbard's remove algorithm
    // =========================================================================

    // -------------------------------------------------------------------------
    // replaceInParent: makes node's parent point to 'replacement' instead of
    // node. 'replacement' may be nullptr (Case 1) or node's only child
    // (Case 2). If node is the root, 'replacement' becomes the new root.
    // -------------------------------------------------------------------------
    void replaceInParent(Node<T>* node, Node<T>* replacement)
    {
        Node<T>* parent = node->parent;

        if (parent == nullptr)                    // node is the root
            root = replacement;
        else if (parent->leftChild == node)       // node is a left child
            parent->leftChild = replacement;
        else                                      // node is a right child
            parent->rightChild = replacement;

        if (replacement != nullptr)               // the link goes both ways:
            replacement->parent = parent;         // child points to grandparent
    }

    // -------------------------------------------------------------------------
    // Case 1 - removeLeaf: the node has no children.
    // Its parent's pointer to it becomes nullptr.
    // -------------------------------------------------------------------------
    void removeLeaf(Node<T>* node)
    {
        replaceInParent(node, nullptr);
        delete node;
    }

    // -------------------------------------------------------------------------
    // Case 2 - removeOneChild: the node has exactly one child.
    // The child (with its whole subtree) moves up and takes the node's place.
    // -------------------------------------------------------------------------
    void removeOneChild(Node<T>* node)
    {
        Node<T>* child = (node->leftChild != nullptr) ? node->leftChild : node->rightChild;
        replaceInParent(node, child);
        delete node;
    }

    // -------------------------------------------------------------------------
    // Case 3 - removeTwoChildren: the node has two children.
    // Hibbard deletion, predecessor version:
    //   1. Find the in-order predecessor: the rightmost node (RMO) of the
    //      left subtree, i.e. the largest value smaller than node->data.
    //   2. Copy the predecessor's value into node.
    //   3. Remove the predecessor. It has no right child, so this is
    //      always Case 1 (leaf) or Case 2 (only a left child).
    // -------------------------------------------------------------------------
    void removeTwoChildren(Node<T>* node)
    {
        // 1. Start at the left child, then go right as far as possible.
        //    Locate the right-most (largest) node on the left subtree.
        Node<T>* rmo = node->leftChild;
        while (rmo->rightChild != nullptr)
            rmo = rmo->rightChild;

        // 2. The predecessor's value replaces the deleted value.
        node->data = rmo->data;

        // 3. Remove the predecessor's original node.
        if (rmo->leftChild == nullptr)
            removeLeaf(rmo);                      // Case 1
        else
            removeOneChild(rmo);                  // Case 2 (left child only)
    }

	// ----------------------------------------------------------------------------------
    // TODO: Test the following method
    // Goal: 'Decorate' the nodes adding their number of children (use the extra field)
    // ----------------------------------------------------------------------------------
	int countDescendants(Node<T>* node) {
		if (node == nullptr) {
			return 0;
		}
		int countLeftChildren = countDescendants(node->leftChild);
		int countRightChildren = countDescendants(node->rightChild);
		//add the total left and right descendants of the node
		node->extra = countLeftChildren + countRightChildren;
		//now, include the current node as a descendant
		return 1 + countLeftChildren + countRightChildren;
	}

	//------------------------------------------------------------------------------
	// Goal: Add to each node its height (leaves are at level zero)
    // -----------------------------------------------------------------------------
	int nodeHeight(Node<T>* node) {
		if (node == nullptr) {
			return 0;
		}
		int leftHeight = nodeHeight(node->leftChild);
		int rightHeight = nodeHeight(node->rightChild);
		//choose the tallest subtree
		node->extra = max(leftHeight, rightHeight);
		//add current level to the height
		return 1 + max(leftHeight, rightHeight);
	}

};
