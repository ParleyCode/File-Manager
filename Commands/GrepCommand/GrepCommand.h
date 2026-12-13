#pragma once

#include "../../FilesInformation.h"
#include <vector>


class GrepCommand{
private:
    FilesInformation& filesinformation;
public:

    void chooseCommand(std::vector<std::string>& arguments);
    void invertedSearch(std::string fileName, std::string searchSubString);
    void searchCommand(std::string fileName, std::string searchSubString);

    GrepCommand(FilesInformation& fi);
};