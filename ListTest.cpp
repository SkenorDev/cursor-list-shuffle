#include <iostream>
#include "List.h"

// Helper function to print the list
void printList(const List& L) {
    std::cout << "List: ";
    List::Node* current = L.frontDummy->next;  // Start from the first actual node
    while (current != L.backDummy) {          // Stop at the back dummy node
        std::cout << current->data << " ";
        current = current->next;
    }
    std::cout << std::endl;
}

void testList() {
    // Test constructor
    List L;
    std::cout << "After constructor: ";
    printList(L);

    // Test insertAfter and insertBefore
    L.insertAfter(10);
    L.insertAfter(20);
    L.insertBefore(5);
    std::cout << "After insertions: ";
    printList(L);

    // Test moveFront, moveBack, moveNext, and movePrev
    L.moveFront();
    std::cout << "After moveFront: ";
    printList(L);
    std::cout << "PeekNext: " << L.peekNext() << std::endl;

    L.moveNext();
    std::cout << "After moveNext: ";
    printList(L);
    std::cout << "PeekPrev: " << L.peekPrev() << std::endl;

    L.moveBack();
    std::cout << "After moveBack: ";
    printList(L);
    std::cout << "PeekPrev: " << L.peekPrev() << std::endl;

    L.movePrev();
    std::cout << "After movePrev: ";
    printList(L);
    std::cout << "PeekNext: " << L.peekNext() << std::endl;

    // Test setAfter and setBefore
    L.setAfter(25);
    L.setBefore(15);
    std::cout << "After setAfter and setBefore: ";
    printList(L);

    // Test eraseAfter and eraseBefore
    L.eraseAfter();
    std::cout << "After eraseAfter: ";
    printList(L);

    L.eraseBefore();
    std::cout << "After eraseBefore: ";
    printList(L);

    // Test front and back
    std::cout << "Front: " << L.front() << std::endl;
    std::cout << "Back: " << L.back() << std::endl;

    // Test length and position
    std::cout << "Length: " << L.length() << std::endl;
    std::cout << "Position: " << L.position() << std::endl;

    // Test clear
    L.clear();
    std::cout << "After clear: ";
    printList(L);

    // Test copy constructor
    List L2 = L;
    std::cout << "Copied list: ";
    printList(L2);

    // Test destructor (will be called automatically when L and L2 go out of scope)
}

int main() {
    testList();
    return 0;
}
