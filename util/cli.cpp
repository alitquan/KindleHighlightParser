#include <iostream> 
#include <fstream>
#include <string> 
#include <vector>
#include "cli.h"


// constants
std::string helpList = "    - ";

cli::cli(AppInterface* target) {
    interface = target;
}

//helpers 
std::vector<std::string> tokenize (std::string cli_input) {
    int current = 0;
    int counter = 0;
    std::vector<char> word_buffer; 
    std::vector<std::string> retVal;
    bool quote = false; 

    for (int i = 0; i < cli_input.length(); i++) {
        char _char = cli_input[i]; 

        if (_char == '"') {
            quote = !quote;
            continue;
        }

        if (quote == false && (_char == ' ' || _char == '\n')) { 

            if (!word_buffer.empty()) { 
                std::string token;

                for (int j = 0; j < word_buffer.size(); j++) {
                    token += word_buffer[j];
                }
                retVal.push_back(token); 
                word_buffer.clear();
            }
        } 

        else {
            word_buffer.push_back(_char);
        } 
    } 


    if (!word_buffer.empty()) {
        std::string token;

        for (int j = 0; j < word_buffer.size(); j++) {
            token += word_buffer[j];
        }

        retVal.push_back(token);
    }

    // debugging 
    for (int token= 0; token < retVal.size(); token++) {
        std::cout <<token<< std::endl;
        std::cout << retVal [token]<< std::endl;
    }
    return retVal;
}

int cli::runcli() {
    std::string command;
    while (true) {
        std::cout << "KINDLE #> ";

        if (!std::getline(std::cin, command)) {
            break;
        }

        std::vector<std::string> tokens = tokenize(command);

        if (tokens.empty()) {
            continue;
        } 

        std::string root_command = tokens[0];

        try {
            if (command == "exit") {
                break;
            }

            // show current value of something 
            if (root_command == "show") {
                if (tokens.size() >= 2) {
                    showCli(tokens[1]);
                }
                else {
                    showCli("");
                } 
            }

            // list these items if possible 
            else if (root_command == "list") {
                if (tokens.size() >= 2) {
                    listCli(tokens[1]);
                }
                else { 
                    listCli("");
                }
            } 
            else if (root_command == "load") { 
               loadCli(tokens); 
            } 
            else if(root_command == "sort") {
                if (interface->isListLoaded())  {
                    sortListCli();
                } 
                else {
                    std::cout << "Select a list first using the 'select' command" << std::endl;
                }
            }
            else if (command == "help" || command == "?") {
                helpCli();
            } 
            else {
                std::cout << std::endl << "Type 'help' for available commands" << std::endl; 

            } 


        }
        catch (const std::exception& e) {
            interface->print(e.what());
        } 

    }

    return 0;
}

void cli::showCli(const std::string& arg1) {
    if (arg1.empty()) {
        std::cout << "Available options:" << std::endl;
        std::cout << helpList << "lot" << std::endl;
        std::cout << helpList << "lots" << std::endl;
        std::cout << helpList << "list" << std::endl;
    }
    else if (arg1 == "lot" || arg1 == "lots") {
        try {
            std::string id = interface->getCurrentLot();
            interface->print("Current Loaded Lot: " + id);
        }
        catch (const std::exception& e) {
            interface->print(e.what());
        }
        
    }
    else if (arg1 == "list") {
        try {
            std::string id = interface->getCurrentList();
            interface->print("Current Loaded list: " + id);
        }
        catch (const std::exception& e) {
            interface->print(e.what());
        }
    }
    else {
        std::cout << "Invalid show option." << std::endl;
    }
}

void cli::loadCli(const std::vector<std::string>& tokens) {
    if (tokens.size() < 2) {
        std::cout << "\nAvailable options:" << std::endl;
        std::cout << helpList << "lot" << std::endl;
        std::cout << helpList << "list" << std::endl;
        return;
    }

    const std::string& firstArg = tokens[1];

    if (firstArg == "list") {
        if (tokens.size() < 3) {
            interface->print("Usage: load list <title>");
            return;
        }

        const std::string& selectedList = tokens[2];

        interface->loadList(selectedList);

        if (!interface->isListLoaded()) {
            interface->print("Invalid list name. Current list is null.");
        }
    }
    else if (firstArg == "lot") {
        if (tokens.size() < 3) {
            interface->print("Usage: load lot <id>");
            return;
        }

        const std::string& selectedLot = tokens[2];

        interface->loadLot(selectedLot);

        interface->print("Lot " + selectedLot + " has been loaded.");
    }
    else {
        interface->print("Invalid load option.");
    }
}

void cli::sortListCli() {
    std::cout << "sortListCli() was called" << std::endl;
    if (interface->isListLoaded() == true) {
        std::cout << "Implement sorting next. " << std::endl; 
    } 
    else {
        std::cout << std::endl << "Select a list first. Hint: use the 'help' and 'load' commands for more info." << std::endl; 

    }
}

void cli::listCli(std::string arg1) {
    try { 
        if (arg1 == "") {
            std::cout << std::endl;
            std::cout << "You did not enter an argument. Here are your options." << std::endl;
            std::cout << "       list" << std::endl;
            std::cout << "       lot" << std::endl;
            std::cout << std::endl;

        }
        else if (arg1 == "lot") {
            std::cout << "Getting available lots .." << std::endl;
            interface->getAvailableLots();
        }
        else if (arg1 == "list") {
            std::cout << "Getting available lists .." << std::endl;
            interface->getAvailableLists();
        }
        else {
            std::cout << "operation not supported" << std::endl;
        }
    }
    catch (const std::exception& e) {
        interface->print(e.what());
    }


}

void cli::helpCli() {
    std::cout << "\n========= AVAILABLE COMMANDS ===========\n";
    std::cout <<"  help | ?   : show help commands" << std::endl; 
    std::cout <<"  show : show the specified structure " << std::endl;
    std::cout <<"  list : show avilable options for the structure " << std::endl;
    std::cout <<"  load : load a structure" << std::endl; 
    std::cout <<"  sort : sort a list if currently loaded \n\n\n"; 
}
