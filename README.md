The List ADT (Abstract Data Type) is a double-ended queue (deque) with a vertical cursor that stands between elements. The cursor position is always defined to be an integer in the range 0 (at the front) to the length of the list (at the back). An empty list consists of only the vertical cursor, with no elements.

This implementation provides a variety of operations to manipulate and access the list, including insertion, deletion, traversal, and searching. The list is implemented as a doubly-linked list with dummy nodes at the front and back for easier edge-case handling.

Features
Core Functionality
Double-Ended Queue: Supports insertion and deletion at both the front and back of the list.

Cursor-Based Navigation: A cursor allows for traversal and manipulation of elements at specific positions.

Dynamic Sizing: The list grows and shrinks dynamically as elements are added or removed.

Key Operations
Accessors:

length(): Returns the number of elements in the list.

front(): Returns the front element.

back(): Returns the back element.

position(): Returns the current cursor position.

peekNext(): Returns the element after the cursor.

peekPrev(): Returns the element before the cursor.

Mutators:

clear(): Resets the list to an empty state.

moveFront(): Moves the cursor to the front of the list.

moveBack(): Moves the cursor to the back of the list.

moveNext(): Advances the cursor to the next position.

movePrev(): Moves the cursor to the previous position.

insertAfter(x): Inserts an element after the cursor.

insertBefore(x): Inserts an element before the cursor.

setAfter(x): Overwrites the element after the cursor.

setBefore(x): Overwrites the element before the cursor.

eraseAfter(): Deletes the element after the cursor.

eraseBefore(): Deletes the element before the cursor.

Advanced Operations:

findNext(x): Searches for x starting from the cursor and moves the cursor to the found position.

findPrev(x): Searches for x starting from the cursor and moves the cursor to the found position.

cleanup(): Removes duplicate elements, leaving only unique elements.

concat(L): Returns a new list that is the concatenation of this list and L.

to_string(): Returns a string representation of the list.

equals(R): Checks if this list is equal to another list R.

Overloaded Operators:

operator<<: Outputs the list to a stream.

operator==: Checks if two lists are equal.

operator=: Assigns the state of one list to another.
Shuffle.cpp
Takes a input then tells how many shuffles to restore original state
ListTest.cpp
Used to test functions from List ADT
