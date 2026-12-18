#include "CopyCommand.h"
#include <exception>
#include <filesystem>

void CopyCommand::copy(std::vector<std::string> &arguments){
    fs::path currentPath = filesInformation.getCurrentPath();
    bool recursiveCopy =  false;
    fs::path source;
    fs::path finalLocation;
    for(int i = 0; i < arguments.size(); ++i){
        if(arguments[i] == "-r"){
            recursiveCopy = true;
        }
        else if(source.empty()){
            source = currentPath / arguments[i];
        }
        else if(finalLocation.empty()){
            finalLocation = currentPath / arguments[i];
        }
    }
    
    if(!fs::exists(source) || !fs::exists(finalLocation)){
        std::cout << "cp: failed to find source file or final file: path does not exist";
        return;
    }
    if(fs::is_directory(source) && !fs::is_empty(source) && recursiveCopy == false){
        std::cout << "cp: failed to copy, -r not specified: directory is not empty\n";
        return;
    }

    if(fs::is_directory(finalLocation)) {
        finalLocation /= source.filename();
    }

    fs::copy(source, finalLocation);
    arguments.clear();
}

CopyCommand::CopyCommand(FilesInformation& fi) : filesInformation(fi){}