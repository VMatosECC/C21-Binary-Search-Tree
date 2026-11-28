#pragma once
#include <ostream>
#include <iomanip>
#include <sstream>
#include <string>
using namespace std;
//------------------------------------------------------------------------------------

template <typename T>
class Node
{
public:
    T     data;
    Node* leftChild     = nullptr;
    Node* rightChild    = nullptr;
    Node* parent        = nullptr;
    int   extra         = 0;        // height, color, DB index, etc.

    // Constructor (uses an initializer list).
    // 'explicit' prevents implicit conversions such as  Node<int> n = 5;
    explicit Node(const T& value) : data(value) {}

    // CAUTION: node copying is disabled.
    // A copy would duplicate the pointers, so two nodes would claim the same
    // children and parent (the classic shallow-copy bug).
    // "= delete" (since C++11) turns any attempt to copy into a compile error.
    Node(const Node&) = delete;
    Node& operator=(const Node&) = delete;

    friend ostream& operator<<(ostream& sout, const Node& node) {
        sout
            << "  A: " <<  &node
            << "  Data: " << left << setw(10) << node.data
            << "  Extra: " << node.extra
            << "  L: " << left << setw(10) << label(node.leftChild)
            << "  R: " << left << setw(10) << label(node.rightChild)
            << "  P: " << left << setw(10) << label(node.parent);
        return sout;
    }

private:
    // Helper: converts a node's data value to a string, or "null" for no node.
    // Works for any type T that supports  stream << value.
    static string label(const Node* n) {
        if (n == nullptr) return "null";
        ostringstream sout;
        sout << n->data;
        return sout.str();
    }
};