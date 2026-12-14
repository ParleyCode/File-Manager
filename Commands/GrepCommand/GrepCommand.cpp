#include "GrepCommand.h"
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <variant>

void GrepCommand::chooseCommand(std::vector<std::string> &arguments){

    std::unordered_map<char, bool> flags{
    //Show amount of matched lines
    {'c', false},
    //Ignore registre of substring
    {'i', false},
    //Do not show lines with selected substring
    {'v', false},
    //Show number of the line
    {'n', false}};
    std::string fileName;
    std::string searchSubString;
    //Including flags choosing path and findable substring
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
    if(flags['v']){
        invertedSearch(fileName, searchSubString);
    }
    if(flags['c']){
        showMatchedLines(fileName, searchSubString);
    }
}

void GrepCommand::invertedSearch(std::string &fileName, std::string &searchSubString){
    std::string line;
    std::fstream fs(currentPath / fileName);
    while(std::getline(fs, line)){
        if(line.find(searchSubString) != std::string::npos){ continue;}
        else{std::cout << line << "\n";}
    }
}

void GrepCommand::searchCommand(std::string &fileName, std::string &searchSubString){

}

void GrepCommand::showMatchedLines(std::string &fileName, std::string &searchSubString){
    
}



GrepCommand::GrepCommand(FilesInformation& fi) : filesinformation(fi){}