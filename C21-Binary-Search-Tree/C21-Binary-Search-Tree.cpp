// C21-Binary-Search-Tree.cpp 


#include <iostream>
#include "Node.h"
#include "BST.h"
using namespace std;

void experiment01() {
    Node<int> n1(20);
    Node<int> n2(10);
    Node<int> n3(30);

    n1.leftChild = &n2;
    n1.rightChild = &n3;
    n2.parent = &n1;
    n3.parent = &n1;

    cout << "n1 " << n1 << endl;
    cout << "n2 " << n2 << endl;
    cout << "n3 " << n3 << endl;
}

void experiment02() {
    //Insert values: 60, 55, 100, 45, 57, 67, 107, 101, 59
    cout << "=== Test: insert and showTree ===\n\n";

    BST<int> tree;
    cout << "Empty tree:\n";
    tree.showTree();

    int values[] = { 60, 55, 100, 45, 57, 67, 107, 101, 59 };

    cout << "\nInserting: ";
    for (int v : values) {
        cout << v << ' ';
        tree.insert(v);
    }
    cout << "\nSize: " << tree.size() << "  (expected 9)\n\n";
    tree.showTree();

    // Duplicates must be rejected and leave the size unchanged.
    cout << "\nInserting 57 again: "
        << (tree.insert(57) ? "added (WRONG)" : "rejected (correct)") << '\n';
    cout << "Size: " << tree.size() << "  (expected 9)\n";

    //Show the tree using BFS (row-wise mode)
    tree.levelOrder();

    //Traditional traversal methods
    cout << "\nPre-order traversal (Root-Left-Right)\n";
    tree.preorder();

}

int main()
{
    //experiment01();
    experiment02();

    cout << "All done!\n";
}

