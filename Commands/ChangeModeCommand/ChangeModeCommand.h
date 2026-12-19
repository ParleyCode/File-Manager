#pragma once
#include "../../FilesInformation.h"
#include <filesystem>
#include <string>
#include <vector>

struct integerPermissionGroup{
    char group;
    bool read = false;
    bool write = false;
    bool execute = false;
};

struct symbolPermissionGroup{
    char group = '\0';
    bool read = false;
    bool write = false;
    bool execute = false;
    char operation = '\0';
};

class ChmodCommand{
private:
    FilesInformation& filesInformation;
    fs::path currentPath = filesInformation.getCurrentPath();
public:
    //Command for choosing the mode 
    void chooseMode(std::vector<std::string>& arguments);
    //Commads for integer parse
    void integerParse(std::string& stringPerms, fs::path filePath);
    void enterPerms(char perms, integerPermissionGroup& group);
    void changePermissions(fs::path filePath, integerPermissionGroup& group);
    //Commands for string parse
    void stringParse(fs::path filePath ,std::string& stringPerms, symbolPermissionGroup& permissions);
    void addPermission(fs::path filePath, char user, char permissionToChange);
    void removePermission(fs::path filePath, char user, char permissionToChange);
    
    void setPermission(fs::path filePaht, char user, std::string permissionToChange);
    ChmodCommand(FilesInformation& fi);
};  