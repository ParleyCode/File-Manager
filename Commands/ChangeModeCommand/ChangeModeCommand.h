#pragma once
#include "../../FilesInformation.h"
#include <filesystem>
#include <string>
#include <vector>

struct permissionGroup{
    char group;
    bool read = false;
    bool write = false;
    bool execute = false;
};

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
    void integerParse(std::string& stringPerms, fs::path filePath);
    void stringParse(std::string& stringPerms, ParsedPerms& permissions);
    void enterPerms(char perms, permissionGroup& group);
    void changePermissions(fs::path filePath, permissionGroup& group);

    ChmodCommand(FilesInformation& fi);
};  