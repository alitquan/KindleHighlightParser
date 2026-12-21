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
    std::cout << "Entering getCurrentLot()" << std::endl;
    std::cout << "currentLot address: " << currentLot << std::endl;
    if (currentLot == nullptr) {
        throw std::runtime_error("No lot has been selected yet.");
    }
    return currentLot->returnID(); 
} 

std::string AppInterface::getCurrentList() {
    if (currentLot== nullptr) {
        throw std::runtime_error("No lot been selected yet.");
    }

    if (currentList == nullptr) { 
        throw std::runtime_error("No list has been selected yet.");
    } 
    return currentList->returnTitle(); 
} 

kList* AppInterface::getCurrentListPtr() {
    return currentList; 

} 

void AppInterface::getAvailableLists() {
    if (currentLot == nullptr) {
        throw std::runtime_error("No lot has been loaded yet. Use the command 'load' to load a lot first.");
    }
    else {
        print ("These are the available titles in your current lot: ");
        currentLot->printTitles();
    }
} 

kList* AppInterface::loadList(std::string targetList) {
    currentList = currentLot->getList(targetList);
    return currentList;
}

kList* AppInterface::loadList(int id) {
    currentList = currentLot->getList(id);
    return currentList;
}

std::vector<kList*>& AppInterface::storeModifiedList(kList* target) {
    modifiedLists.push_back(target);
    return modifiedLists; 
}

void AppInterface::getModifiedLists() {
    if (modifiedLists.size() <= 0) {
        throw std::runtime_error("No work has been done.");
    }
    else {
        for (int i = 0; i < modifiedLists.size(); i++) {
            std::cout << "    " << i << "    " << modifiedLists[i] << "    " << modifiedLists[i]->returnDetails();
        }

    }
}


kList* AppInterface::getModifiedListPtr() {
    // TODO create a pointer in AppInterface and have the user select it. Maybe as default only you have it such that it selects the first modified list 
    if (modifiedLists.size() > 0) {
        return modifiedLists[0];
    } 

    throw std::runtime_error("Nothing has been modified yet" );
}

kLot* AppInterface::loadLot(std::string id) {
    for (kLot* lot : collections) {
        if (lot->checkID(id)) {
            currentLot = lot;
            currentList = nullptr;

            return currentLot;
        }
    }
    throw std::runtime_error("Lot not found: " + id);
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
        print ("The list is empty");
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

    outfile << "Title: " << title << std::endl;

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

void AppInterface::print(std::string message) {
    std::cout << std::endl; 
    std::cout << message; 
    std::cout << std::endl; 
    std::cout << std::endl; 
} 



