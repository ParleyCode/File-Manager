#include "TreeCommand.h"
#include <cstddef>
#include <filesystem>
#include <string>
#include <vector>

void TreeCommand::showTree(fs::path path, std::string tabs, int& directories, int& notDirectories){
    static std::string initialTabs = "│";
    fs::path currentPath = filesInformation.getCurrentPath();
    if(!fs::exists(path) || !fs::is_directory(path)){
        std::cout << "tree: failed to show thee: no such directory or its a file\n";
        return;
    }
    fs::directory_iterator iterator(path);
    fs::directory_iterator end;
    std::vector<fs::directory_entry> files;
    static int directoryAmount = 0;
    static int filesAmount = 0;
    static int recursionAmount = 0;
    for(const auto& entry : fs::directory_iterator(path)){
        files.push_back(entry);
    }
    for(size_t i = 0; i < files.size(); ++i){
        if(fs::is_directory(files[i])){
            ++directories;
            ++recursionAmount;
            if(i + 1 == files.size() && recursionAmount > 1){
                std::cout << tabs << "  └──" << (path / files[i]).filename().string() << "\n";
                if(recursionAmount > 1){
                    showTree(path / files[i], tabs + std::string("   "), directories, notDirectories);
                    tabs = tabs.erase(tabs.size() - 3);
                    tabs = tabs + std::string("   ");
                }
                else{
                    showTree(path / files[i], tabs + std::string("   "), directories, notDirectories);
                    tabs = tabs.erase(tabs.size() - 3);
                    tabs = tabs + std::string("   ");
                }
            }
            else if(recursionAmount == 1){
                std::cout << "├──" << (path / files[i]).filename().string() << "\n";
                if(recursionAmount > 1){
                    showTree(path / files[i], tabs + std::string("  │"), directories, notDirectories);
                }
                else{
                    showTree(path / files[i], tabs + std::string("   "), directories, notDirectories);
                }
            }
            else{
                std::cout << tabs << "  ├──" << (path / files[i]).filename().string() << "\n";
                if(recursionAmount > 1){
                    showTree(path / files[i], tabs + std::string("  │"), directories, notDirectories);
                }
                else{
                    showTree(path / files[i], tabs + std::string("   "), directories, notDirectories);
                }
            }
            --recursionAmount;
            continue;
        }
        if(recursionAmount == 0){
            ++notDirectories;
            std::cout << "├──" << files[i].path().filename().string() << "\n";
            continue;
        }
        if(i + 1 == files.size()){
            ++notDirectories;
            std::cout << tabs << "  └──" << files[i].path().filename().string() << "\n";
        }
        else{
            ++notDirectories;
            std::cout << tabs << "  ├──" << files[i].path().filename().string() << "\n";
        }
    }

}



TreeCommand::TreeCommand(FilesInformation& fi) : filesInformation(fi){}