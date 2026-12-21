#ifndef CLI_H
#define CLI_H
#include <iostream> 
#include <fstream>
#include <string> 
#include "../AppInterface.h"

class cli {
    

    private:
        AppInterface* interface;
        void helpCli();

    public:
        cli(AppInterface* target); 
        int runcli();
        void loadCli(const std::vector<std::string>& tokens);
        void listCli(std::string arg1);
        void sortListCli();
        void showCli(const std::string& arg1);
};
#endif

