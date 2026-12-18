#include "DiskUsageCommand.h"
#include <filesystem>


void DiskUsage::recursiveCheck(fs::path path, int& globalFolderSize, int recursiveEntry){
    int localMemoryUsage = 0;
    for(const auto& entry : fs::directory_iterator(path)){
        if(fs::is_directory(entry)){
            ++recursiveEntry;
            int localFolderSize = 0;
            recursiveCheck(path / entry, globalFolderSize, recursiveEntry);
            --recursiveEntry;
        }
        else{
            localMemoryUsage += fs::file_size(entry);
        }
    }
    globalFolderSize += localMemoryUsage;
    if(recursiveEntry == 0){
        std::cout << static_cast<int>(localMemoryUsage + globalFolderSize)<< "\t" << path.string() << "\n";
    }
    else{
        std::cout << localMemoryUsage << "\t" << path.string() << "\n";
    }
}

DiskUsage::DiskUsage(FilesInformation& fi) : filesInformation(fi){}