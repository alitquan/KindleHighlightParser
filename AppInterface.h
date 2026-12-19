#ifndef APPINTERFACE_H
#define APPINTERFACE_H

#include "ds/kLot.h"
#include "ds/kList.h"
#include "ds/kNode.h"
#include <vector>  

class AppInterface {

    private: 
        std::vector<kLot*> collections; 
        kLot* currentLot = nullptr;
        kList* currentList = nullptr;


    public:
        void listLots();
        std::string getCurrentList();
        std::string getCurrentLot();
        void getAvailableLists(); 
        void getAvailableLots(); 
        bool isListLoaded();
        void addLot(kLot* new_lot);
        kLot* loadLot(std::string id);
        kList* loadList(std::string id);
        std::vector<kNode*> sortList(std::string id);

};
#endif 
