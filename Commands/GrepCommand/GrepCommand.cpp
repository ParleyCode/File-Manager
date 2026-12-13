#include "GrepCommand.h"
#include <cstdio>
#include <filesystem>
#include <string>
#include <unordered_map>

void GrepCommand::chooseCommand(std::vector<std::string> &arguments){
    bool showMatchedStringsAmount = false;
    bool invertedSearch = false;
    bool showStingNumber = false;
    bool ignoreRegistre = false;
    std::unordered_map<char, bool> flags{
    //Show amount of matched lines
    {'c', false},
    //Ignore registre of substring
    {'i', false},
    //Do not show lines with selected substring
    {'v', false},
    //Show number of the line
    {'n', false}};
    fs::path currentPath = filesinformation.getCurrentPath();
    std::string fileName;
    std::string searchSubString;
    for(int i = 0; i < arguments.size(); ++i){
        if(arguments[i][0] != '-'){
            if(searchSubString.empty()){
                searchSubString = arguments[i];
            }
            else if(fileName.empty()){
                if(fs::exists(currentPath / arguments[i])){
                    fileName = arguments[i];
                }
                else{
                    std::cout << "grep: failed to search, unknown file for " << arguments[i];
                    return;
                }
            }
            else{
                std::cout << "grep: failed to search, too much arguments";
                return;
            }
        }
        else{
            for(size_t c = 1; c < arguments[i].size(); ++c){
                char flag = arguments[i][c];
                auto it = flags.find(flag);
                if(it != flags.end()){
                    it->second = true;
                }
                else{
                    std::cout << "grep: error unkown flag for '" << flag << "'\n";
                    return;
                }
            }
        }
    }
}

GrepCommand::GrepCommand(FilesInformation& fi) : filesinformation(fi){}