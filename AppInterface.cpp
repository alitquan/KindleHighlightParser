#include "AppInterface.h"
#include <iostream> 
#include <fstream>
#include <filesystem> 

std::string OUTPUT_DIR = "exports";

void AppInterface::addLot(kLot* new_lot) {
    collections.push_back(new_lot);
} 


void AppInterface::listLots() {
    for (kLot* lot: collections) {
        lot->listData();
    }
} 

void AppInterface::getAvailableLots() {
    listLots();
}

bool AppInterface::isListLoaded() {
    if (currentList == nullptr) {
        return false;
    }
    else {
        return true;
    }
}

std::string AppInterface::getCurrentLot() {
    return currentLot->returnID(); 
} 

std::string AppInterface::getCurrentList() {
    return currentList->returnTitle(); 
} 

void AppInterface::getAvailableLists() {
    currentLot->printTitles();
} 

kList* AppInterface::loadList(std::string targetList) {
    currentList = currentLot->getList(targetList);
    return currentList;
}

kLot* AppInterface::loadLot(std::string id) {
    kLot* retVal;
    for (kLot* lot: collections) {
        if (lot->checkID(id)) {
            retVal = lot;
            currentLot = retVal;
            return retVal;
        }
    }
    return retVal;
} 

int createFile(std::string filename) { 
    std::cout << "This is my name: " << filename << std::endl;
    std::ofstream MyFile(filename);
    MyFile << "naruto singh";
    MyFile.close();
    return 0;
} 


void AppInterface::exportList(kList* choice) {
    kNode* iterator = choice->returnHead();

    if (iterator == nullptr) {
        std::cout << "The list is empty" << "\n";
        return;
    }

    std::string title = iterator->getTitle(); 

    std::filesystem::create_directories(OUTPUT_DIR);
    std::string output = OUTPUT_DIR + "/" + title + ".txt"; 
    std::ofstream outfile (output);

    if (!outfile.is_open()) {
        std::cerr << "Failed to open: " << output << std::endl;
        return;
    }

    //skip the sentinel node 
    iterator = iterator->getNext();

    
    while (iterator != nullptr) {
        outfile << iterator->getLocPage();
        outfile << iterator->getBody(); 
        outfile << "\n";
        outfile << "\n";
        iterator = iterator->getNext();
    }

}














