#include "DiskFreeCommand.h"
#include <cstddef>
#include <filesystem>
#include <iomanip>
#include <ios>
#include <sstream>
#include <string>

void DiskFree::chooseCommand(std::vector<std::string> &arguments){
    if(arguments.empty() || (arguments.size() == 1 && arguments[0] == "-h")){
        std::cout << "df: failed to show information: nothing to show about\n";
        return;
    }
    bool showSimple = false;
    fs::path elementPath;
    for(const auto& element : arguments){
        if(element == "-h"){
            showSimple = true;
        }
        else{
            if(fs::exists(currentPath / element)){
                elementPath = currentPath / element;
            }
            else{
                std::cout << "df: failed to show information: no such file or directory\n";
                return;
            }
        }
    }
    if(showSimple) showSimpledInformation(elementPath);
    else showDiskInformation(elementPath);
    arguments.clear();
}

void DiskFree::showDiskInformation(fs::path elementPath){
    auto information = fs::space(elementPath);
    std::cout << "Filename\tDisk size\tAvaliable disk space\tUsed disk space\t\tFree disk space \n" 
    << elementPath.filename().string() <<"\t"<< information.capacity <<"\t\t" << information.available << "\t\t" 
    << information.capacity - information.free <<"\t\t"<< information.free << "\n";
}


void DiskFree::showSimpledInformation(fs::path elementPath){
    auto information = fs::space(elementPath);
    std::string diskCapacity = chooseSimpleForm(information.capacity);
    std::string usedSpace = chooseSimpleForm(information.capacity - information.free);
    std::string freeSpace = chooseSimpleForm(information.free);
    std::string avaliableSpace = chooseSimpleForm(information.available);

    std::cout << "Filename\tDisk size\tAvaliable disk space\tUsed disk space\t\tFree disk space \n" 
    << elementPath.filename().string() <<"\t"<< diskCapacity <<"\t\t" << avaliableSpace << "\t\t\t" 
    << usedSpace <<"\t\t\t"<< freeSpace << "\n";
}

std::string DiskFree::chooseSimpleForm(std::uintmax_t size){
long double fileSize = size;
std::ostringstream result;
if(fileSize < 1024){ 
    result << std::fixed << std::setprecision(2) << fileSize;
    return result.str() + "B";} 
else if(fileSize < (1024 * 1024)) {
    result << std::fixed << std::setprecision(2) << fileSize / 1024;
    return result.str() + "KB";}
else if(fileSize < (1024*1024*1024)) {
    result << std::fixed << std::setprecision(2) << fileSize / (1024*1024);
    return result.str() + "MB";}
else if(fileSize < (1024ULL*1024*1024*1024)) {
    result << std::fixed << std::setprecision(2) << fileSize / (1024*1024*1024);
    return result.str() +  "GB";}
else return "error";
}

DiskFree::DiskFree(FilesInformation& fi) : filesInformation(fi){};