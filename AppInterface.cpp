#include "AppInterface.h"
#include "ds/kLot.h"
#include <string>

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


