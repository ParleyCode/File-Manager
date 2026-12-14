#include "GrepCommand.h"
#include <cstddef>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <cctype>
#include <variant>

void GrepCommand::chooseCommand(std::vector<std::string> &arguments){
    GrepOptions options;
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
    if(flags['i']){
        options.ignoreRegistre = true;
    }
    if(flags['n']){
        options.showLineNumber = true;
    }
    if(flags['c']){
        options.showMatchedLinesAmount = true;
    }
    if(flags['v']){
        invertedSearch(fileName, searchSubString, options);
    }
    else{
        searchCommand(fileName, searchSubString, options);
    }

}

void GrepCommand::invertedSearch(std::string &fileName, std::string &searchSubString, GrepOptions& options){
    std::string line;
    std::string subStringCopy = searchSubString;
    std::string lineCopy;
    int lineNumber = 0;
    int matchedLines = 0;
    std::fstream fs(currentPath / fileName);

    if(options.ignoreRegistre == true) for(size_t i = 0; i < subStringCopy.size(); ++i){subStringCopy[i] = std::tolower(subStringCopy[i]);}
    while(std::getline(fs, line)){
        if(line.empty()) continue;
        lineNumber++;
        lineCopy = line;
        for(size_t i = 0; i < subStringCopy.size(); ++i) subStringCopy[i] = std::tolower(subStringCopy[i]);
        for(size_t i = 0; i < lineCopy.size(); ++i) lineCopy[i] = std::tolower(lineCopy[i]);
        if(options.ignoreRegistre == true && lineCopy.find(subStringCopy) != std::string::npos) continue;
        else if(options.ignoreRegistre == false && line.find(searchSubString) != std::string::npos) continue;
        else{
            if(line.find(searchSubString) == std::string::npos){
            if(options.showLineNumber == true){std::cout<<lineNumber<<"  "<<line<<"\n";matchedLines++;} 
            else{std::cout << line << "\n";matchedLines++;}}
        }
    }
    if(options.showMatchedLinesAmount == true) std::cout << "Amount of matched lines: " << matchedLines << "\n";

}

void GrepCommand::searchCommand(std::string &fileName, std::string &searchSubString, GrepOptions& options){
    std::string line;
    std::string subStringCopy = searchSubString;
    std::string lineCopy;
    int lineNumber = 0;
    int matchedLines = 0;
    std::fstream fs(currentPath / fileName);

    if(options.ignoreRegistre == true) for(size_t i = 0; i < subStringCopy.size(); ++i){subStringCopy[i] = std::tolower(subStringCopy[i]);}
    while(std::getline(fs, line)){
        if(line.empty()) continue;
        lineNumber++;
        lineCopy = line;
        for(size_t i = 0; i < subStringCopy.size(); ++i) subStringCopy[i] = std::tolower(subStringCopy[i]);
        for(size_t i = 0; i < lineCopy.size(); ++i) lineCopy[i] = std::tolower(lineCopy[i]);
        if(options.ignoreRegistre == true && lineCopy.find(subStringCopy) == std::string::npos) continue;
        else if(options.ignoreRegistre == false && line.find(searchSubString) == std::string::npos) continue;
        else{
            if(line.find(searchSubString) != std::string::npos || lineCopy.find(subStringCopy) != std::string::npos){
            if(options.showLineNumber == true){ std::cout<<lineNumber<<"  "<<line<<"\n"; ++matchedLines;}
            else{std::cout << line << "\n"; ++matchedLines;}}
        }
    }
    if(options.showMatchedLinesAmount == true) std::cout << "Amount of matched lines :" <<matchedLines << "\n";
}


GrepCommand::GrepCommand(FilesInformation& fi) : filesinformation(fi){}