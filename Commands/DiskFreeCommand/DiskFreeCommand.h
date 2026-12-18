#pragma once

#include "../../FilesInformation.h"
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>


class DiskFree{
private:
    FilesInformation& filesInformation;
    fs::path currentPath = filesInformation.getCurrentPath();
public:
    void chooseCommand(std::vector<std::string>& arguments);
    void showDiskInformation(fs::path elementPath);
    void showSimpledInformation(fs::path elementPath);
    std::string chooseSimpleForm(std::uintmax_t size);
    DiskFree(FilesInformation& fi);
};