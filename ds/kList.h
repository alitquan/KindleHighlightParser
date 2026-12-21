#ifndef K_LIST_H
#define K_LIST_H
#include "kNode.h"

#include <string>
#include <vector> 

class kList {
    private:
        kNode* head;
        kNode* tail;
        kNode* current;
        std::string title;
        std::string details;
        int length;

    
    public: 

        // create the root node of the book's annotation list
        kList(const std::string title);
       
        // copy constructor 
        kList(const kList& other);

        // create a node based on the arguments and insert at the end of the list 
        void insertEnd(std::string _body, std::string _type, std::string _page, std::string _loc, int timeIndex, std::string timestamp);
        void insertEnd(const kNode* node);

        std::string returnTitle() const;
        std::string returnDetails() const;
        void currentMove();
        void traverseNode();
        void printContents();
        kNode* returnHead();
        int returnLength(); 
        std::vector <kList> splitList () const;
        kList sort();
        kList merge(kList one, kList two); 
        ~kList();
};
#endif 
