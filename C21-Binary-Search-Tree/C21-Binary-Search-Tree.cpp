// C21-Binary-Search-Tree.cpp 


#include <iostream>
#include "Node.h"
#include "BST.h"
using namespace std;

// ---------------------------------------------------------------------------------
// Prototypes
// ---------------------------------------------------------------------------------
void experiment01();    //Test node linking - Make a tree 'by-hand'
void experiment02();    //Make a BST, test insert and traversal
void experiment03();    //Make a BST - test remove a leaf node (Hibbard's a'gorithm)
void experiment04();    // Make a BST - test removal of a node having one child only
void experiment05();    // Make a BST - test removal of a node having two children
void report(BST<int>& tree, int v, string note); //remove node v - show comments
int  main();

// --------------------------------------------------------------------------------
void experiment01() {
    //      20
    //     /  \
    //    10  30

    Node<int> n1(20);   
    Node<int> n2(10);   
    Node<int> n3(30);   

    n1.leftChild  = &n2;
    n1.rightChild = &n3;
    n2.parent = &n1;
    n3.parent = &n1;

    cout << "n1 " << n1 << endl;
    cout << "n2 " << n2 << endl;
    cout << "n3 " << n3 << endl;
}

// ----------------------------------------------------------------------------------------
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

    //Additional methods
    cout << "\nCount descendants " << tree.countDescendants() << endl;
    tree.showTree();

    cout << "\nCalculate node height\n";
    tree.nodeHeight();
    tree.showTree();
}

// ---------------------------------------------------------------------------------
void experiment03()
{
    cout << "=== Test: remove - Case 1 (leaf) ===\n\n";

    BST<int> tree;
    for (int v : { 60, 55, 100, 45, 57, 67, 107, 101, 59 })
        tree.insert(v);
    tree.showTree();

    // Leaves in this tree: 45, 59, 67, 101
    for (int v : { 59, 45, 101 }) {
        cout << "\nRemove " << v << ": "
            << (tree.remove(v) ? "removed" : "NOT removed")
            << "   size = " << tree.size() << '\n';
        tree.showTree();
    }

    // 57 became a leaf after 59 was removed
    cout << "\nRemove 57 (now a leaf): "
        << (tree.remove(57) ? "removed" : "NOT removed")
        << "   size = " << tree.size() << '\n';
    tree.showTree();

    cout << "\nRemove 999 (not in tree): "
        << (tree.remove(999) ? "removed (WRONG)" : "not found (correct)") << '\n';

    // Edge case: the root is the only node, so it is also a leaf.
    BST<int> single;
    single.insert(42);
    cout << "\nSingle-node tree, remove 42: "
        << (single.remove(42) ? "removed" : "NOT removed")
        << "   size = " << single.size() << '\n';
    single.showTree();
}



// -----------------------------------------------------------------------------------
void report(BST<int>& tree, int v, string note)
{
    cout << "\nRemove " << v << " " << note << ": "
        << (tree.remove(v) ? "removed" : "NOT removed")
        << "   size = " << tree.size() << '\n';
    tree.showTree();
}

// ----------------------------------------------------------------------------------------
void experiment04()
{
    cout << "=== Test: remove - Case 2 (one child) ===\n\n";

    BST<int> tree;
    for (int v : { 60, 55, 100, 45, 57, 67, 107, 101, 59 })
        tree.insert(v);
    tree.showTree();

    report(tree, 57, "(only a RIGHT child: 59)");
    report(tree, 107, "(only a LEFT child: 101)");

    // If the parent pointers were not updated, these Case 1 deletions
    // of the nodes that moved up would fail or corrupt the tree.
    report(tree, 59, "(moved up, now a leaf)");
    report(tree, 101, "(moved up, now a leaf)");

    // Node with one child whose child has its own subtree
    report(tree, 55, "(only a LEFT child: 45)");

    // Edge case: the ROOT has one child, so the child becomes the new root.
    BST<int> chain;
    for (int v : { 10, 20, 30, 25 })
        chain.insert(v);
    cout << "\n--- Chain tree ---\n";
    chain.showTree();
    report(chain, 10, "(root, only a RIGHT child)");
    report(chain, 20, "(new root, only a RIGHT child)");
    report(chain, 30, "(new root, only a LEFT child)");
    report(chain, 25, "(last node: Case 1)");
}

// ----------------------------------------------------------------------------------
void experiment05() {

	cout << "=== Test: remove - Case 3 (two children) ===\n\n";

	BST<int> tree;
	for (int v : { 60, 55, 100, 45, 57, 67, 107, 101, 59 })
		tree.insert(v);
	tree.showTree();

	report(tree, 60, "(root; predecessor 59 is two right-turns deep)");
	report(tree, 55, "(predecessor 45 is the left child itself)");
	report(tree, 100, "(predecessor 67 is the left child itself)");

	// Predecessor that has its own LEFT child -> step 3 uses Case 2.
	BST<int> t2;
	for (int v : { 50, 30, 70, 20, 40, 35 })
		t2.insert(v);
	cout << "\n--- Second tree ---\n";
	t2.showTree();
	report(t2, 50, "(predecessor 40 has a left child: 35)");

	// Stress test: keep deleting the root until the tree is empty.
	// Exercises all three cases and every root-replacement path.
	BST<int> t3;
	for (int v : { 60, 55, 100, 45, 57, 67, 107, 101, 59 })
		t3.insert(v);
	cout << "\n--- Delete everything, smallest first ---\n";
	for (int v : { 45, 55, 57, 59, 60, 67, 100, 101, 107 })
		t3.remove(v);
	cout << "size = " << t3.size() << "  (expected 0)\n";
	t3.showTree();

}



// ----------------------------------------------------------------------------------
int main()
{
    //experiment01(); //Test node linking - Make a tree 'by-hand'
    experiment02(); //Make a BST, test insert and traversal
    //experiment03();  //Make a BST - test remove a leaf node (Hibbard's a'gorithm)
    //experiment04(); // Make a BST - test removal of a node having one child only
    //experiment05();  // Make a BST - test removal of a node having two children
    cout << "All done!\n";
}

