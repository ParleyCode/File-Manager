#include "FindCommand.h"
#include <filesystem>
#include <vector>

void FindCommand::findInDirectory(fs::path filePath, std::string findableFile, fs::path &finalPath){
    std::vector<fs::directory_entry> files;
    for(const auto& entry : fs::directory_iterator(filePath)){
        files.push_back(entry);
    }
    for(size_t i = 0; i < files.size(); ++i){
        if(files[i].path().filename().string() == findableFile){
            finalPath = files[i].path();
            break;
        }
        if(fs::is_directory(files[i]) && 
        files[i].path().filename().string()[0] != '.' &&
        files[i].path().filename().string() != "PortProton"){
            findInDirectory(filePath / files[i], findableFile,finalPath);
        }
    }
}

void FindCommand::showDirectoryStorage(fs::path pathToDirectory){
    for(const auto& entry : fs::directory_iterator(pathToDirectory)){
        if(fs::is_directory(entry)){
            std::cout << entry.path().string() << "/\n";
        }
        else{
        std::cout << entry.path().string() << "\n";
        }
    }
}
FindCommand::FindCommand(FilesInformation& fi): filesInformation(fi){}