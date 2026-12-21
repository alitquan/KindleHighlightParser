#ifndef APPINTERFACE_H
#define APPINTERFACE_H

#include "ds/kLot.h"
#include "ds/kList.h"
#include "ds/kNode.h"
#include <vector>  
#include <iostream>
#include <fstream>
#include <string> 

class AppInterface {

    private: 
        std::vector<kLot*> collections; 
        kLot* currentLot = nullptr;
        kList* currentList = nullptr;
        std::vector<kList*> modifiedLists;


    public:
        void listLots();
        std::string getCurrentList();
        std::string getCurrentLot();
        kList* getCurrentListPtr();
        kList* getModifiedListPtr();
        void getAvailableLists(); 
        void getAvailableLots(); 
        void getModifiedLists();
        bool isListLoaded();
        std::vector<kList*>& storeModifiedList(kList* target);
        void addLot(kLot* new_lot);
        kLot* loadLot(std::string id);
        kList* loadList(std::string id);
        kList* loadList(int id);
        std::vector<kNode*> sortList(std::string id);
        int createFile(std::string filename);
        static void exportList(kList* choice); 
        static void print(std::string message);
};
#endif 
