#include "kList.h"
#include "kLot.h"


kLot::kLot(std::string title) {
    id = title;
} 

void kLot::listData() {
    std::cout <<"========" << std::endl;
    std::cout << "Lot ID: " << id << std::endl;
    std::cout << "Number of Titles: " << numTitles << std::endl;
    for (kList* list: klists) {
        std::cout << "   - " << (list->returnTitle()) << std::endl;
    }
    std::cout <<"========" << std::endl;
}


bool kLot::checkID(std::string _id) {
    if (id == _id) {
        return true;
    }
    return false;
} 

std::string kLot::returnID() {
    return id;
}

// returns the list if it already exists 
// returns pointer to new list if it doesn't exist
kList* kLot::addList(std::string title) {

    for (kList* book_list : klists) {
        if (book_list->returnTitle() == title) {
            std::cout << "Title Already Exists" << std::endl;
            return book_list; 
        } 
    } 
    kList* new_list = new kList(title);
    klists.push_back(new_list);
    numTitles++;
    return new_list;
}


kList* kLot::getList(std::string title) {
    for (kList* book_list : klists) {
        if (book_list->returnTitle() == title) {
            return book_list; 
        } 
    } 
    return nullptr;
}

kList* kLot::getList(int index) {
    if (index < 0 || index > klists.size()) {
        throw std::out_of_range(
            "Invalid list index: " + std::to_string(index)
        );
    } 
    return klists[index]; 
} 

// diagnostic
void kLot::printTitles() { 
    int titlePos = 0;
    std::cout << std::endl; 
    std::cout << "------ getBooks() START ------" << std::endl; 
    std::cout << "Number of Titles : "<< numTitles << std::endl; 
    int count; 

    for (kList* book_list : klists) {
        std::cout << "    " << titlePos << "   " << book_list->returnTitle() << std::endl; 
        titlePos++;
    }

    std::cout << "------ getBooks() END ------" << std::endl; 
    std::cout << std::endl; 
} 


void kLot::printLists() {
    for (kList* book_list : klists) {
        book_list->printContents();
    }
} 

kLot::~kLot() {
    for (kList* book_list : klists) {
        delete book_list;
    }
}

