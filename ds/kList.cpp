#include "kList.h" 
#include <iostream>
#include <string> 
#include <vector>

// create a new list that represent entries of a book
kList::kList(std::string _title): 
    title(_title),
    length(0),
    head(new kNode(_title)),
    tail(head),
    current(head){
        title = _title;
    }

// copy constructor 
kList::kList(const kList& other) {
    // reset values
    head = nullptr;
    tail = nullptr;
    length = 0; 

    const kNode* iterator = other.head; 

    while (iterator != nullptr) {
        kNode* newNode = new kNode(*iterator);
        newNode->setNext(nullptr);

        if (head == nullptr) {
            head = newNode;
            tail = newNode; 
        }
        else {
            tail->setNext(newNode);
            tail = newNode;
        } 
        iterator = iterator->getNext();
    }
    length = other.length;
}

// void kList::insertEnd(std::string _body, std::string _type, std::string _page, std::string _loc, int _timeIndex, std::string _timestamp) {
//     kNode* newNode = new kNode(_body, _page, _type, _loc, _timeIndex, _timestamp); 
//     tail->setNext(newNode);
//     tail = newNode; 
// }
void kList::insertEnd(
    std::string _body,
    std::string _type,
    std::string _page,
    std::string _loc,
    int _timeIndex,
    std::string _timestamp
) {
    std::cout << "\n=== INSERT DEBUG ===" << std::endl;
    std::cout << "List address: " << this << std::endl;
    std::cout << "Old tail: " << tail << std::endl;
    std::cout << "Body: " << _body << std::endl;

    kNode* newNode = new kNode(
        _body, _type, _page, _loc, _timeIndex, _timestamp
    );

    std::cout << "New node: " << newNode << std::endl;

    tail->setNext(newNode);
    tail = newNode;

    std::cout << "Updated tail: " << tail << std::endl;
    std::cout << "=== INSERT COMPLETE ===\n" << std::endl;
    length++;
}


void kList::insertEnd(const kNode* node) {
    if (node == nullptr) {
        return;
    }

    kNode* newNode = new kNode(*node);
    newNode->setNext(nullptr);

    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    }
    else {
        tail->setNext(newNode);
        tail = newNode;
    }

    length++;
}

void kList::currentMove() {
    std::string _body = current->getBody(); 
    current = current ->getNext(); 
    std::cout << _body << std::endl; 
} 

void kList::traverseNode() {
    if (current == nullptr) {
        return;
    }
    std::string HEADER = "======="; 
    std::string _output = current->getAll(); 
    current = current ->getNext(); 
    std::cout << HEADER << std::endl << _output << std::endl << std::endl; 
} 

void kList::printContents(){ 
    std::cout << "\n=== kList TRAVERSAL ===" << std::endl;
    std::cout << "List address: " << this << std::endl;
    std::cout << "Title: " << title << std::endl;
    std::cout << "Head: " << head << std::endl;
    std::cout << "Tail: " << tail << std::endl;

    kNode* temp = head;
    int index = 0;

    while (temp != nullptr) {
        std::cout << "\nNODE " << index << std::endl;
        std::cout << "Address: " << temp << std::endl;
        std::cout << "Next: " << temp->getNext() << std::endl;
        std::cout << "Contents:\n" << temp->toString() << std::endl;

        temp = temp->getNext();
        index++;
    }

    std::cout << "\nTOTAL NODES: " << index << std::endl;
    std::cout << "=== TRAVERSAL COMPLETE ===" << std::endl;
}


std::string kList::returnTitle() const {
    return head->getTitle();
}

        
std::string kList::returnDetails() const {
    return details;
}

kNode* kList::returnHead() {
    return head;
}

int kList::returnLength() {
    return length;
} 

    std::vector <kList> kList::splitList() const {
    std::vector <kList> retVal;
    retVal.reserve(2);
    int midpoint = length / 2; 
    int counter = 0;
    kList listOne = kList(returnTitle());
    kList listTwo = kList(returnTitle());

    kNode* pointer = head ? head->getNext() : nullptr;

    while (pointer != nullptr) {
        std::cout << pointer->toString() << std::endl; 

        if (counter < midpoint) { 
            listOne.insertEnd(pointer);
        }
        else { 
            listTwo.insertEnd(pointer);
        } 
        counter++; 
        pointer = pointer->getNext();
    }

    retVal.push_back(listOne);
    retVal.push_back(listTwo);

    return retVal;
}

kList kList::sort() {
    kList temp = kList(*this);
    temp.details= "This list has been sorted.";
    
    std::vector<kList> halves = temp.splitList(); 
    kList half1 = halves[0];
    kList half2 = halves[1]; 

    if(temp.returnLength() < 2) {
        return temp; 
    } 

    if (half1.returnLength() < 2 && half2.returnLength() < 2 ) {
        return merge(half1,half2);
    }
    else if (half1.returnLength() < 2) {
        return merge (half1, half2.sort());

    } 
    else if (half2.returnLength() < 2) {
        return merge (half1.sort(), half2);
    }
    else {
        return merge(half1.sort(),half2.sort());
    }
    return temp; 
}

kList kList::merge(kList one, kList two) { 
    kList temp = kList(head->getTitle());
    kNode* oneIterator = one.returnHead(); 
    kNode* twoIterator = two.returnHead(); 

    // the head node doesn't contain data 
    oneIterator = oneIterator ? oneIterator->getNext() : nullptr;
    twoIterator = twoIterator ? twoIterator->getNext() : nullptr;

    // this is used to append the other list 
    kNode* finisher = nullptr;

    while (oneIterator != nullptr && twoIterator != nullptr) {
        if (oneIterator->timeIndex < twoIterator->timeIndex) {
            temp.insertEnd(oneIterator); 
            oneIterator = oneIterator->getNext();
        } 
        else {
            temp.insertEnd(twoIterator); 
            twoIterator = twoIterator->getNext(); 
        }
    } 

    if (oneIterator != nullptr) {
        finisher = oneIterator;
        while(finisher != nullptr) {
            temp.insertEnd(finisher);
            finisher = finisher->getNext();
        } 
    }

    if (twoIterator != nullptr) {
        finisher = twoIterator;
        while(finisher != nullptr) {
            temp.insertEnd(finisher);
            finisher = finisher->getNext();
        } 
    }

    return temp;
}


kList::~kList() {
    kNode* current = head; 
    while (current != nullptr) {
        kNode* nextNode = current->getNext();
        delete current; 
        current = nextNode;
    } 
} 

