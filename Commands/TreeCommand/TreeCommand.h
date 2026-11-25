#pragma once

#include "../../FilesInformation.h"
#include <string>
#include <vector>

class TreeCommand{
private:
    FilesInformation& filesInformation;
public:

    void showTree(fs::path path, std::string tab);
    TreeCommand(FilesInformation& fi);
};