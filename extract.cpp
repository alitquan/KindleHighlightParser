#include <iostream> 
#include <fstream>
#include <string> 
#include "ds/kUtil.h"
#include "ds/kLot.h" 
#include "ds/kNode.h"
#include "util/cli.h"
#include "AppInterface.h"


kLot readFile(std::string filename) {
    int lineNumber = 0;
    // offset variables (assume that line break is index 0) 
    int TITLE = 1; 
    int META  = 2; 
    int BODY  = 4; 
    // 3 is missing since 3rd line after line break is typically empty space

    std::string linebreak = "==========";
    std::string pageMarker= "page";
    std::string dateMarker= "Added on";
    std::string line;
    std::string kTitle, kExtractType, kPage, kBody, kLoc, kTime; 
    int kTimeIndex;

    // management system 
    kLot base ("generic");
    kList* new_title = nullptr;


    // need kDate 
    std::ifstream MyReadFile(filename);

    while (getline(MyReadFile, line)) {
        if (line.compare(linebreak)==0) {
            std::cout << lineNumber << " -- Line Detected -- " << std::endl; 
            std::cout << lineNumber << "  " << line << std::endl;

            // Save the completed Kindle entry
            if (new_title != nullptr && !kBody.empty()) {
                new_title->insertEnd(
                    kBody,
                    kExtractType,
                    kPage,
                    kLoc,
                    kTimeIndex,
                    kTime
                );
            }

            // Reset variables for the next entry
            kTitle.clear();
            kExtractType.clear();
            kPage.clear();
            kLoc.clear();
            kBody.clear();
            kTime.clear();
            kTimeIndex = 0;
            new_title = nullptr;
            lineNumber = 0;
            continue;
        }
        else {
            lineNumber++;
        }

        // acquire the title here 
        if (lineNumber == TITLE) {
            std::cout << "TITLE :" << line << std::endl;
            kTitle = line; 

            // add title to creation if needed 
            new_title = base.addList(kTitle);
            if (new_title) {
                std::cout << "kLot -- adding a title: " << new_title << std::endl;
                base.printTitles();
            }

        } 
        // acquire the metadata here 
        if (lineNumber == META) {
            std::cout << "META:" << line << std::endl;  


            // acquire highlight type 
            std::string type_marker = "- Your "; 
            auto type_marker_start = line.find(type_marker);
            std::string type_temp = line.substr(type_marker_start+ type_marker.length());
            std::string extractType  = type_temp.substr(0,type_temp.find(" ")); 
            std::cout << "META -- Note Type: " << extractType << std::endl;
            kExtractType = extractType;

            // acquire the page number range 
            std::string page_marker = "";
            auto pos = line.find("page ");
            if (pos != std::string::npos) {
                page_marker = "page ";
            } else {
                pos = line.find("location ");
                if (pos != std::string::npos) {
                    page_marker = "location ";
                }
            }

            auto pgNumber = line.find(page_marker);

            if (pgNumber != std::string::npos) {
                pgNumber += page_marker.length();

                auto pageEnd = line.find(" |", pgNumber);
                std::string page = line.substr(pgNumber, pageEnd - pgNumber);

                std::cout << page << '\n';
                std::cout << "META -- DETECTED PAGE NUMBER         : " << page<< std::endl;

                if (page_marker == "page ") {
                    kPage = page;
                }

                // need to test out a sample with location to be sure
                if (page_marker == "location ") {
                    kLoc = page;
                }

            }


            auto pgDate   = line.find("Added on"); 
            
            // the 1 covers a whitespace
            auto date= line.substr(pgDate + 1 + dateMarker.size());
            std::cout << "META -- DETECTED DATE        : " << date << std::endl;

            // sample output: Monday, September 15, 2025 8:25:58 PM
            auto _token1 = date.rfind(" ");
            auto am_pm = date.substr(_token1);
            auto _token2 = date.substr(0,_token1).rfind(" "); 
            auto time_dhs = date.substr(_token2); 
            std::cout << "META -- AM/PM : " << am_pm << std::endl; 
            std::cout << "META -- HMS   : " << time_dhs << std::endl; 

            // acquire the date
            std::string timestamp= rmDayFromDate(date); 
            int timestampIndex = dateToIndex(timestamp);
            std::cout << "CALCULATED -- TIMESTAMP: " << timestamp << std::endl; 
            std::cout << "CALCULATED -- TIMESTAMP INDEX: " << timestampIndex << std::endl; 
            kTime = timestamp;
            kTimeIndex = timestampIndex;
        } 

        // acquire the body here 
        if (lineNumber >= BODY) {
            std::cout << "BODY:" << line << std::endl;  
            kBody += line;
            kBody += " ";
        } 
        
        // SUGGESTION: check for kLists -- cache results that work or have been used recently? 
        // std::cout << line << std::endl; 
        //
        //
        //
        // IDEA -- create an extraction function here to decouple from code??? 
    } 

    // edge case -- last entry 
    if (new_title != nullptr && !kBody.empty()) {
        new_title->insertEnd(
            kBody,
            kExtractType,
            kPage,
            kLoc,
            kTimeIndex,
            kTime
        );
        new_title->printContents();
    }


    base.printLists();
    return base;
} 


// int test1() {
//     createFile("shawndaty.txt");
//     readFile("shawndaty.txt"); 
//     return 0;
// }

int test2() {
    readFile("sample.txt");
    return 0;

} 

// can it read? 
int test3() {
    readFile("tests/clippings1.txt");
    return 0;
}


// run the command line 
int test6() {
    AppInterface app;
    kLot one = readFile("tests/clippings1.txt");
    app.addLot(&one);
    // app.listLots();
    cli terminal = cli(&app);
    terminal.runcli();
    return 0;
}


// testing out the split functionality on kList 
int test7() {
    kList book("Test Book");

    // Create seven test highlights
    for (int i = 1; i <= 7; i++) {
        book.insertEnd(
            "Highlight " + std::to_string(i),
            "Highlight",
            "10",
            "100",
            i,
            "Test Timestamp"
        );
    }

    std::vector<kList> result = book.splitList();

    std::cout << "\n=== SPLIT TEST ===\n";

    for (int i = 0; i < result.size(); i++) {
        std::cout << "\n=== LIST " << i + 1 << " ===\n";

        kNode* pointer = result[i].returnHead();
        pointer = pointer ? pointer->getNext() : nullptr;

        int counter = 0;

        while (pointer != nullptr) {
            std::cout << pointer->getBody() << std::endl;
            std::cout << "Address: " << pointer << std::endl;

            counter++;
            pointer = pointer->getNext();
        }

        std::cout << "Total highlights: " << counter << std::endl;
    }

    return 0;
}


// Testing merge sort functionality on kList
int test8() {
    kList book("Test Book");

    std::vector<int> indexes = {8, 3, 7, 1, 6, 2, 5, 4, 9};

    for (int i : indexes) {
        book.insertEnd(
            "Highlight " + std::to_string(i),
            "Highlight",
            "10",
            "100",
            i,
            "Test Timestamp"
        );
    }

    std::cout << "\n=== MERGE SORT TEST ===\n";

    // Display original list
    std::cout << "\n=== ORIGINAL LIST ===\n";

    kNode* pointer = book.returnHead();
    pointer = pointer ? pointer->getNext() : nullptr;

    while (pointer != nullptr) {
        std::cout << pointer->getBody()
                  << " | Time Index: " << pointer->timeIndex
                  << " | Address: " << pointer << std::endl;

        pointer = pointer->getNext();
    }

    // Execute merge sort
    kList sorted = book.sort();

    std::cout << "\n=== SORTED LIST ===\n";

    pointer = sorted.returnHead();
    pointer = pointer ? pointer->getNext() : nullptr;

    int counter = 0;
    bool isSorted = true;
    bool correctValues = true;

    while (pointer != nullptr) {
        std::cout << pointer->getBody()
                  << " | Time Index: " << pointer->timeIndex
                  << " | Address: " << pointer << std::endl;

        // Verify ascending order
        if (pointer->getNext() != nullptr) {
            if (pointer->timeIndex >
                pointer->getNext()->timeIndex) {
                isSorted = false;
            }
        }

        // Verify expected value
        if (pointer->timeIndex != counter + 1) {
            correctValues = false;
        }

        counter++;
        pointer = pointer->getNext();
    }

    // Verify that the original list is unchanged
    bool originalUnchanged = true;
    int originalCounter = 0;

    pointer = book.returnHead();
    pointer = pointer ? pointer->getNext() : nullptr;

    while (pointer != nullptr) {
        if (originalCounter >= indexes.size() ||
            pointer->timeIndex != indexes[originalCounter]) {
            originalUnchanged = false;
        }

        originalCounter++;
        pointer = pointer->getNext();
    }

    originalUnchanged = originalUnchanged &&
                        originalCounter == indexes.size();

    bool correctLength = counter == indexes.size() &&
                         sorted.returnLength() == indexes.size();

    // Test results
    std::cout << "\n=== TEST RESULTS ===\n";

    std::cout << "Expected highlights: " << indexes.size() << "\n";
    std::cout << "Actual highlights:   " << counter << "\n";

    std::cout << "Correct length:     "
              << (correctLength ? "PASS" : "FAIL") << "\n";

    std::cout << "Ascending order:    "
              << (isSorted ? "PASS" : "FAIL") << "\n";

    std::cout << "Correct values:     "
              << (correctValues ? "PASS" : "FAIL") << "\n";

    std::cout << "Original unchanged: "
              << (originalUnchanged ? "PASS" : "FAIL") << "\n";

    bool passed = correctLength && isSorted &&
                  correctValues && originalUnchanged;

    std::cout << "\nMERGE SORT TEST: "
              << (passed ? "PASS" : "FAIL") << std::endl;

    kList* retList = & sorted;
    AppInterface::exportList(retList);

    return passed ? 0 : 1;
}


int test9() {
    AppInterface app;
    kLot one = readFile("tests/clippings1.txt");
    app.addLot(&one);
    // app.listLots();
    cli terminal = cli(&app);
    terminal.runcli();
    return 0;
}


int main() {
    // test7();
    // test8();
    // test6();
}
