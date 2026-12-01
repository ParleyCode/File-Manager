#pragma once

#include "../../FilesInformation.h"

class FindCommand{
private:
    FilesInformation& filesInformation;
public:
    void findInDirectory(fs::path filePath, std::string findableFile, fs::path& finalPath);
    void getFindableName();

    FindCommand(FilesInformation& fi);
};