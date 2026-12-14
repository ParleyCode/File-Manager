#pragma once

#include "../../FilesInformation.h"
#include <vector>


class GrepCommand{
private:
    FilesInformation& filesinformation;
    fs::path currentPath = filesinformation.getCurrentPath();
public:

    void chooseCommand(std::vector<std::string>& arguments);
    void invertedSearch(std::string& fileName, std::string& searchSubString);
    void showMatchedLines(std::string& fileName, std::string& searchSubString);
    void searchCommand(std::string& fileName, std::string& searchSubString);

    GrepCommand(FilesInformation& fi);
};