# Binary Search Tree in C++ (Templates)

A generic **Binary Search Tree (BST)** written in modern C++ as a teaching
example. It covers node design, insertion, four traversal orders, a sideways
tree display, and **Hibbard deletion** with all three cases.

The code favors readability over cleverness. Every method is short and
commented, and the whole tree lives in two header files.

---

## Features

| Operation | Method | Notes |
|---|---|---|
| Insert | `insert(value)` | Iterative. Returns `false` for duplicates. |
| Delete | `remove(value)` | Hibbard deletion (predecessor version). Returns `false` if the value is not found. |
| Sideways display | `showTree()` | Reverse in-order (right, node, left): prints in descending order. |
| Breadth-first | `levelOrder()` | Row by row, one level per line, using a queue. |
| Pre-order | `preorder()` | Root, left, right |
| In-order | `inorder()` | Left, root, right: prints in ascending order. |
| Post-order | `postorder()` | Left, right, root |
| Size / empty | `size()`, `empty()` | O(1) |

The tree works with any type `T` that supports `operator<` and printing with
`operator<<` (for example `int`, `double`, `std::string`).

---

## Files

| File | Contents |
|---|---|
| `Node.h` | `Node<T>`: data, left/right/parent pointers, an `extra` field, and `operator<<` |
| `BST.h` | `BST<T>`: the tree class. Every member function is defined inside the class. |
| `main.cpp` | Test driver |

Both classes are templates, so everything lives in headers. There is no
`.cpp` to compile for the tree itself.

---

## Building

### Visual Studio 2022
1. Create an empty C++ **Console App** project.
2. Add `Node.h`, `BST.h` and `main.cpp` to the project.
3. Make sure the language standard is **C++17 or later**
   (Project → Properties → C/C++ → Language).
4. Press **Ctrl+F5**.

### g++ / clang++
```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o bst
./bst
```

---

## Usage

```cpp
#include <iostream>
#include "BST.h"

int main()
{
    BST<int> tree;
    for (int v : { 60, 55, 100, 45, 57, 67, 107, 101, 59 })
        tree.insert(v);

    tree.levelOrder();
    tree.inorder();

    tree.remove(59);    // Case 1: leaf
    tree.remove(57);    // Case 2: one child
    tree.remove(60);    // Case 3: two children (root)

    tree.levelOrder();
}
```

The values above produce this tree:

```
              60
          /        \
        55          100
       /  \        /    \
     45    57    67      107
             \           /
              59       101
```

### Sample output

```
Level Order (Row-wise, left to right)
Level 0: 60
Level 1: 55 100
Level 2: 45 57 67 107
Level 3: 59 101
```

`showTree()` prints every node with its links, in descending order:

```
Reverse In_Order Traversal (DESC Ordering)
Data: 107  L: 101  R: null  P: 100  Extra: 0
Data: 101  L: null  R: null  P: 107  Extra: 0
Data: 100  L: 67  R: 107  P: 60  Extra: 0
Data: 67  L: null  R: null  P: 100  Extra: 0
Data: 60  L: 55  R: 100  P: null  Extra: 0
...
```

---

## Hibbard deletion

`remove` finds the node and handles one of three cases:

1. **Leaf (no children).** The parent's pointer to the node becomes `nullptr`.
2. **One child.** The child, with its whole subtree, moves up to take the
   node's place.
3. **Two children.** The node's value is replaced by its **in-order
   predecessor**: the rightmost node of its left subtree, which is the largest
   value smaller than the one being deleted. The predecessor has no right
   child, so removing it is always Case 1 or Case 2.

Cases 1 and 2 share one helper, `replaceInParent`, which updates **both**
directions of the link: the parent's child pointer and the child's `parent`
pointer.

> Hibbard's original algorithm (1962) uses the in-order *successor* instead.
> The two versions are mirror images and work equally well.

---

## Design notes

- **No copying.** `Node` and `BST` delete their copy constructor and copy
  assignment (`= delete`). A copy would share pointers (a shallow copy), so
  two objects would claim the same nodes.
- **`explicit` node constructor.** This prevents accidental conversions such
  as `Node<int> n = 5;`.
- **Only `operator<` is needed.** Equality is what remains when neither
  `a < b` nor `b < a` is true, the same requirement `std::set` has.
- **Memory.** The destructor frees every node in post-order (children before
  parent).
- **The `extra` field.** `Node` reserves an `int` for extensions such as
  height (AVL trees), color (red-black trees) or a record index.

---

## Complexity

| Operation | Average (balanced) | Worst case (degenerate) |
|---|---|---|
| `insert`, `remove`, search | O(log n) | O(n) |
| Traversals | O(n) | O(n) |

The tree does not rebalance itself. Inserting values in sorted order produces
a chain with O(n) height. Self-balancing trees (AVL, red-black) fix this.

---

## Possible extensions

- `contains(value)` as a public search method
- `height()`, `min()`, `max()`
- Traversals that take an `std::ostream&` and are marked `const`
- A deep-copy constructor for the whole tree
- AVL or red-black balancing, using the `extra` field
