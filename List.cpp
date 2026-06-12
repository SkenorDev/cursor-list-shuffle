#include<iostream>
#include<string>
#include<stdexcept>
#include"List.h"

// Node constructor
List::Node::Node(ListElement x){
    data = x;
    next = nullptr;
    prev = nullptr;
 }
// Creates a new List in the empty state.
List::List() {
    
    frontDummy = new Node(0);  
    backDummy = new Node(0);

   
    frontDummy->next = backDummy;
    backDummy->prev = frontDummy;

    beforeCursor = frontDummy;
    afterCursor = backDummy;

    pos_cursor = 0;
    num_elements = 0;

    //std::cout << "***called standard constructor" << std::endl;
}
 // Copy Constructor.
 List::List(const List& L) {
    frontDummy = new Node(0);
    backDummy = new Node(0);

    frontDummy->next = backDummy;
    backDummy->prev = frontDummy;

    beforeCursor = frontDummy;
    afterCursor = backDummy;

    pos_cursor = 0;
    num_elements = 0;

    Node* current = L.frontDummy->next;  
    while (current != L.backDummy) {
        insertBefore(current->data);
        current = current->next;
    }

    //std::cout << "***called copy constructor: " << this->to_string() << std::endl;
}
List::~List() {
    Node* current = frontDummy->next;

    while (current != backDummy) {
        Node* nextNode = current->next;
        delete current;                
        current = nextNode;          
    }

    delete frontDummy;
    delete backDummy;

    //std::cout << "***called destructor" << std::endl;
}

 // Access functions -----------------------------------------------------------
 int List::length() const{
    return(num_elements);
 }

 ListElement List::front() const {
    if (num_elements == 0) {
        throw std::length_error("List: front(): empty List");
    }
    return frontDummy->next->data;
}


ListElement List::back() const {
    if (num_elements == 0) {
        throw std::length_error("List: back(): empty List");
    }
    return backDummy->prev->data;  // Skip the dummy node
}

 int List::position() const{
    return(pos_cursor);
 }


  ListElement List::peekNext() const{
    if (afterCursor == backDummy) {
        throw std::range_error("peekNext: cursor at end of list");
    }
    return afterCursor->data;
    
  }

 
  ListElement List::peekPrev() const{
    if (beforeCursor == frontDummy) {
        throw std::range_error("peekPrev: cursor at beginning of list");
    }
    return beforeCursor->data;
  }


//  // Manipulation procedures -------------------------------------------------


  void List::clear(){
    Node* current = frontDummy->next;

    while (current != backDummy) {
        Node* nextNode = current->next;
        delete current;                
        current = nextNode;          
    }
    frontDummy->next = backDummy;
    backDummy->prev = frontDummy;
    beforeCursor = frontDummy;
    afterCursor = backDummy;
    pos_cursor = 0;
    num_elements = 0;
  }

 
 void List::moveFront(){
    if (num_elements == 0) {
        throw std::range_error("List: moveFront(): empty List");
    }
    pos_cursor = 0;
    beforeCursor = frontDummy;
    afterCursor = frontDummy->next;
 }

 
  void List::moveBack(){
    if (num_elements == 0) {
        throw std::length_error("List: moveBack(): empty List");
    }
    pos_cursor = num_elements;
    afterCursor = backDummy;
    beforeCursor = backDummy->prev;
  }

 
  ListElement List::moveNext(){
    if (num_elements == 0) {
        throw std::length_error("List: moveNext(): empty List");
    }
    if(backDummy==afterCursor){
        throw std::range_error("List: moveNext():s at dummy");
    }
    beforeCursor = afterCursor;
    afterCursor = afterCursor->next;
    pos_cursor++;
    return beforeCursor->data;
  }


  ListElement List::movePrev(){
    if (num_elements == 0) {
        throw std::length_error("List: movePrev(): empty List");
    }
    if(frontDummy==beforeCursor){
        throw std::range_error("List: movePrev(): at dummy");
    }
    afterCursor = beforeCursor;
    beforeCursor = beforeCursor->prev;
    pos_cursor--;
    return afterCursor->data;
  }

 
  void List::insertAfter(ListElement x) {
    Node* newNode = new Node(x);
    newNode->next = afterCursor;
    newNode->prev = beforeCursor;
    beforeCursor->next = newNode;
    afterCursor->prev = newNode;
    afterCursor = newNode;
    num_elements++;
}

 
void List::insertBefore(ListElement x) {
    Node* newNode = new Node(x);
    newNode->next = afterCursor;
    newNode->prev = beforeCursor;
    beforeCursor->next = newNode;
    afterCursor->prev = newNode;
    beforeCursor = newNode;
    pos_cursor++;
    num_elements++;
}


 
  void List::setAfter(ListElement x){
    afterCursor->data=x;
  }


  void List::setBefore(ListElement x){
    beforeCursor->data = x;
    }

    void List::eraseAfter() {
        if (afterCursor == backDummy) {
            throw std::range_error("eraseAfter: nothing to erase\n");
            
        }
        Node* toDelete = afterCursor;
        beforeCursor->next = toDelete->next;
        toDelete->next->prev = beforeCursor;
        afterCursor = toDelete->next;
        delete toDelete;
        num_elements--;
    }

 
  void List::eraseBefore() {
    if (beforeCursor == frontDummy) {
        throw std::range_error("eraseBefore: nothing to erase\n");
       
    }
    Node* toDelete = beforeCursor;
    toDelete->prev->next = afterCursor;
    afterCursor->prev = toDelete->prev;
    beforeCursor = toDelete->prev;
    pos_cursor--;
    delete toDelete;
    num_elements--;
}

//  // Other Functions ---------------------------------------------------------

  int List::findNext(ListElement x){
    int count=1;
    Node* n=afterCursor;

    while(n->data!=x&&n!=backDummy){
        count++;
        n=n->next;
    }
    if(n->data==x){
        beforeCursor=n;
        afterCursor=n->next;
        pos_cursor+=count;
        return pos_cursor;
    }
    beforeCursor=n;
    afterCursor=n->next;
    pos_cursor=num_elements;
    return -1;
  }

  int List::findPrev(ListElement x){
    int count=-1;
    Node* n=beforeCursor;

    while(n->data!=x&&n!=frontDummy){
        count--;
        n=n->prev;
    }

    if(n->data==x){
        beforeCursor=n->prev;
        afterCursor=n;
        pos_cursor+=count;
        return pos_cursor;
    }
    beforeCursor=n;
    afterCursor=n->prev;
    pos_cursor=0;
    return -1;
  }


  void List::cleanup() {
    if (num_elements == 0) {
        throw std::length_error("List: cleanup(): empty List");
    }
    Node* restoreB=beforeCursor;
    Node* restoreA=afterCursor;
    int restorePos = pos_cursor;
    moveFront();
    Node* current= frontDummy->next;
    while (current!=backDummy){ 
        afterCursor=current->next;
        beforeCursor=current->prev;
       //printf("done %d\n",current->data);
        while (findNext(current->data) != -1) {
           eraseBefore();
            
            }
current=current->next;
        }
        beforeCursor=restoreB;
        afterCursor=restoreA;
        pos_cursor = restorePos;
        if(restorePos>num_elements){
            moveBack();
        }
    }




List List::concat(const List& L) const {
    List newList;
    Node* current= this->frontDummy->next;
    while(current!=this->backDummy){
        newList.insertAfter(current->data);
        newList.moveNext();
        current=current->next;
    }
    current= L.frontDummy->next;
    while(current!=L.backDummy){
        newList.insertAfter(current->data);
        newList.moveNext();
        current=current->next;
    }
    newList.moveFront();
    return newList;
  }

//Other Functions


  std::string List::to_string() const{
    Node* N = frontDummy->next;
    std::string s = "";
    while(N!=backDummy){
        s += std::to_string(N->data)+" ";
        N = N->next;
    }
    return s;
  }

  bool List::equals(const List& R) const{
    if(this->num_elements!=R.num_elements){
        return false;
    }
    if (this->num_elements == 0) {
        return true;  // Both lists are empty
    }
    Node* currentthis=this->frontDummy;
    currentthis=currentthis->next;
    Node* currentR=R.frontDummy;
    currentR=currentR->next;
    while(currentthis!=this->backDummy){
        if(currentthis->data!=currentR->data){
            return false;
        }
        currentR=currentR->next;
        currentthis=currentthis->next;
    }
    return true;
  }


//  // Overriden Operators -----------------------------------------------------
 

std::ostream& operator<<( std::ostream& stream,  const List& L ) {
    return stream << L.to_string();
 }


// operator==()
// Returns true if and only if Queue A equals Queue B, as defined by member
// member function equals().
bool operator==(const List& A, const List& B){
   return A.equals(B);
}

List& List::operator=(const List& L) {
    if (this != &L) {  // Check for self-assignment
        List temp = L;  // Create a copy of L
        std::swap(frontDummy, temp.frontDummy);
        std::swap(backDummy, temp.backDummy);
        std::swap(beforeCursor, temp.beforeCursor);
        std::swap(afterCursor, temp.afterCursor);
        std::swap(pos_cursor, temp.pos_cursor);
        std::swap(num_elements, temp.num_elements);
    }
    return *this;
}
//  List& operator=( const List& L );
  
