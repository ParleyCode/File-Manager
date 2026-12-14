#pragma once
#include "../../FilesInformation.h"
#include <filesystem>
#include <string>
#include <vector>

struct ParsedPerms{
    fs::perms user;
    fs::perms permissions;
    char operation;
};

class ChmodCommand{
private:
    FilesInformation& filesInformation;
    fs::path currentPath = filesInformation.getCurrentPath();
public:
    void chooseMode(std::vector<std::string>& arguments);
    void integerParse(std::string& stringPerms, ParsedPerms& permissions);
    void stringParse(std::string& stringPerms, ParsedPerms& permissions);
};  