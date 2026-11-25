#include "TreeCommand.h"
#include <filesystem>
#include <string>

void TreeCommand::showTree(fs::path path, std::string tabs){
    static std::string initialTabs = "│";
    fs::path currentPath = filesInformation.getCurrentPath();
    if(!fs::exists(path) || !fs::is_directory(path)){
        std::cout << "tree: failed to show thee: no such directory or its a file\n";
        return;
    }
    std::cout << tabs << path.filename().string() << "\n";
    for(const auto& entry : fs::directory_iterator (path)){
        std::string localTabs = tabs + std::string("────");
        if(fs::is_directory(entry)){
            showTree(path / entry, localTabs);
        }
        else {
        std::cout << localTabs<< entry.path().filename().string() << "\n";
        std::cout << initialTabs << "\n";
        }
    }
}



TreeCommand::TreeCommand(FilesInformation& fi) : filesInformation(fi){}