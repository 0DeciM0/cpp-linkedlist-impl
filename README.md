C++ Linked List Template Library

A light, single-header C++ implementation of a generic Singly Linked List. This library is written with help of C++ templates, so the linked list class object created can store int (integer) numbers, string and user define data type objects etc.

🚀 Features

Generic: It can be used with a generic data type (``).

Standard Operations: push_back, push_front, pop_back, pop_front, insert and erase.

Iterator-like Access: Allows access through Node pointers.

Safely: It tries to manages problems with empty list (some kind of error treatment).

Memory: It automatically frees memory (destructor defined).

📦 Installation

This is a header-only library. simply copy llist. hpp to your project and include it.

#include "llist.hpp"

💻 Usage Example

Here is a simple example showing how to use the library with `int` and `std::string`.

```cpp
#include <iostream>
#include <string>
#include "llist.hpp"

int main() {
    // 1. Create a list of Integers
    linkedlist<int> numbers;
    
    // Add elements
    numbers.push_back(10);
    numbers.push_back(20);
    numbers.push_front(5);
    
    std::cout << "Numbers: ";
    numbers.print(); // Output: 5 10 20

    // Remove elements
    numbers.pop_back();
    std::cout << "After pop_back: ";
    numbers.print(); // Output: 5 10

    // 2. Create a list of Strings
    linkedlist<std::string> names;
    names.push_back("Alice");
    names.push_back("Bob");
    names.insert(names.begin(), "Charlie"); // Insert at specific position

    std::cout << "Names: ";
    names.print(); // Output: Charlie Alice Bob
    
    return 0;
}

📚 API Reference

 Core Methods
- push_back(T val): Adds element to the end.
- push_front(T val): Adds element to the beginning.
- pop_back(): Removes the last element.
- pop_front(): Removes the first element.
- insert(Node* pos, T val): Inserts `val` before the node `pos`.
- erase(Node* pos): Removes the node at `pos`.
- clear(): Removes all elements.

 Utility / Accessors
- size(): Returns number of elements.
- isEmpty(): Returns true if empty.
- front(): Returns reference to first element data.
- back(): Returns reference to last element data.
- begin(): Returns pointer to the first node.
- end(): Returns pointer to the "past-the-end" node (sentinel).

⚠️ Notes
- The end() method returns a sentinel node (not the last valid node), similar to std::vector::end(). Do not dereference end().