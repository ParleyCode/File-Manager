#include "ChangeModeCommand.h"
#include <cstddef>
#include <filesystem>
#include <string>

void ChmodCommand::chooseMode(std::vector<std::string> &arguments){
    std::string argument = arguments[0];
    fs::path filePath = currentPath / arguments[1];

    if(argument[0] >= '0' && argument[0] <= '7'){
        for(const char c : argument){
            if(c >= '0' && c <= '7'){}
            else{
                std::cout << "chmod: error to change permissions: unknown format for " << argument << "\n";
                return;
            }
        }
        integerParse(argument, filePath);
    }
    else{
            if(argument.find_first_not_of("ugoa+-=rwx") == std::string::npos){
                size_t lastUsersEnter = argument.find_last_of("ugo");
                size_t firstPermsEnter = argument.find_first_of("wrx");
                size_t operationPosition = argument.find_first_of("-=+");
                if(operationPosition == std::string::npos || firstPermsEnter == std::string::npos || lastUsersEnter == std::string::npos){
                    std::cout << "chmod: failed to change permission: unkown format for " << argument << "\n";
                    return;
                }
                if(operationPosition > firstPermsEnter){
                    std::cout << "chmod: failed to change permission: wrong order of command in " << argument << "\n";
                    return;
                }
                if(lastUsersEnter > operationPosition){
                    std::cout << "chmod: failed to change permission: wrong order of command in " << argument << "\n";
                    return;
                }
                if(firstPermsEnter < lastUsersEnter){
                    std::cout << "chmod: failed to change permission: wrong order of command in " << argument << "\n";
                    return;
                }
                /*for(size_t i = 0; i < argument.size();){
                    if(argument[i] == 'a' ||argument[i] == 'g' || argument[i] == 'o' || argument[i] == 'u'){
                        if(argument[i + 1] == '-' || argument[i + 1] == '+' || argument[i + 1] == '='){
                            if(argument[i+2] == 'w' || argument[i+2] == 'r' || argument[i+2] == 'x'){
                                i += 3;
                                continue;
                            }else{std::cout << "chmod: error to change permissions: unknown format for " << argument << "\n"; return;}
                        }
                        else{std::cout << "chmod: error to change permissions: unknown format for " << argument << "\n"; return;}

                    }
                    else{std::cout << "chmod: error to change permissions: unknown format for " << argument << "\n"; return;}
                }*/
            }
            else{std::cout << "chmod: error to change permissions: unknown format for " << argument << "\n"; return;}
        stringParse(filePath, argument);
}}

void ChmodCommand::integerParse(std::string &stringPerms, fs::path filePath){
    std::string ownerPerms;
    std::string groupPerms;
    std::string otherPerms;
    for(const auto c : stringPerms){
        if(ownerPerms.empty()){ownerPerms = c; integerPermissionGroup owner; enterPerms(c, owner); owner.group = 'u'; changePermissions(filePath, owner);}
        else if(groupPerms.empty()){groupPerms = c; integerPermissionGroup group; enterPerms(c, group); group.group = 'g'; changePermissions(filePath, group);}
        else if(otherPerms.empty()){otherPerms = c; integerPermissionGroup others; enterPerms(c, others); others.group = 'o'; changePermissions(filePath, others);}
    }
}


void ChmodCommand::changePermissions(fs::path filePath, integerPermissionGroup &group){
    fs::perms currentPerms = fs::status(filePath).permissions();
    if(group.group == 'u'){
        if(group.read){
            currentPerms |= fs::perms::owner_read;
        }
        if(group.write){
            currentPerms |= fs::perms::owner_write;
        }
        if(group.execute){
            currentPerms |= fs::perms::owner_exec;
        }
    }
    else if(group.group == 'g'){
        if(group.read){
            currentPerms |= fs::perms::group_read;
        }
        if(group.write){
            currentPerms |= fs::perms::group_write;
        }
        if(group.execute){
            currentPerms |= fs::perms::group_exec;
        }
    }    
    else if(group.group == 'o'){
        if(group.read){
            currentPerms |= fs::perms::others_read;
        }
        if(group.write){
            currentPerms |= fs::perms::others_write;
        }
        if(group.execute){
            currentPerms |= fs::perms::others_exec;
        }
    }
    fs::permissions(filePath, currentPerms);
}
void ChmodCommand::enterPerms(char perms, integerPermissionGroup &group){
    if(perms == '7'){
        group.execute = true;
        group.read = true;
        group.write = true;
    }
    else if(perms == '6'){
        group.read = true;
        group.write = true;
    }
    else if (perms == '5') {
        group.read = true;
        group.execute = true;
    }
    else if(perms == '3'){
        group.write = true;
        group.execute = true;
    }
    else if(perms == '4'){
        group.read = true;
    }
    else if (perms == '2'){
        group.write = true;
    }
    else if (perms == '1') {
        group.execute = true;
    }
}

void ChmodCommand::stringParse(fs::path filePath, std::string &stringPerms){
    size_t operationPointer = stringPerms.find_first_of("=-+");
    if(operationPointer == std::string::npos){
        std::cout << "chmod: failed to change permissions: unknown command for " << stringPerms << "\n";
        return;
    }
    std::string users = stringPerms.substr(0, operationPointer);
    char operation = stringPerms[operationPointer];
    std::string parameteres = stringPerms.substr(operationPointer + 1);
    if(users.find_first_of("ugo") == std::string::npos){
        std::cout << "chmod: failed to change permissions: unknown user group for " << users << "\n";
        return;
    }
    if(parameteres.find_first_not_of("wrx") != std::string::npos){
        std::cout << "chmod: failed to change permission: unknown perms for " << parameteres << "\n";
        return;
    }
    for(const auto userGroup :  users){
            if(operation == '+'){
                addPermission(filePath, userGroup, parameteres);
            }
            else if(operation == '-'){
                removePermission(filePath, userGroup, parameteres);
            }
            else if(operation == '='){
                setPermission(filePath, userGroup, parameteres);
            }
    }
}

void ChmodCommand::addPermission(fs::path filePath, char user, std::string permissionToChange){
    fs::perms currentPerms = fs::status(filePath).permissions();
    for(const auto permission : permissionToChange){
        if(user == 'u'){
            if(permission == 'r') currentPerms |= fs::perms::owner_read;
            if(permission == 'w') currentPerms |= fs::perms::owner_write;
            if(permission == 'x') currentPerms |= fs::perms::owner_exec;
        }
        else if(user == 'g'){
            if(permission == 'r') currentPerms |= fs::perms::group_read;
            if(permission == 'w') currentPerms |= fs::perms::group_write;
            if(permission == 'x') currentPerms |= fs::perms::group_exec;
        }
        else if(user == 'o'){
            if(permission == 'r') currentPerms |= fs::perms::others_read;
            if(permission == 'w') currentPerms |= fs::perms::others_write;
            if(permission == 'x') currentPerms |= fs::perms::others_exec;
        }
    }
    fs::permissions(filePath, currentPerms);
}

void ChmodCommand::removePermission(fs::path filePath, char user, std::string permissionToChange){
    fs::perms currentPerms = fs::status(filePath).permissions();
    for(const auto permission : permissionToChange){
        if(user == 'u'){
            if(permission == 'r') currentPerms &= ~fs::perms::owner_read;
            if(permission == 'w') currentPerms &= ~fs::perms::owner_write;
            if(permission == 'x') currentPerms &= ~fs::perms::owner_exec;
        }
        else if(user == 'g'){
            if(permission == 'r') currentPerms &= ~fs::perms::group_read;
            if(permission == 'w') currentPerms &= ~fs::perms::group_write;
            if(permission == 'x') currentPerms &= ~fs::perms::group_exec;
        }
        else if(user == 'o'){
            if(permission == 'r') currentPerms &= ~fs::perms::others_read;
            if(permission == 'w') currentPerms &= ~fs::perms::others_write;
            if(permission == 'x') currentPerms &= ~fs::perms::others_exec;
        }
    }
    fs::permissions(filePath, currentPerms);
}

void ChmodCommand::setPermission(fs::path filePath, char user, std::string permissionToChange){
    fs::perms currentPerms = fs::status(filePath).permissions();
    fs::perms permissionsToAdd = fs::perms::none;
    fs::perms userMask = fs::perms::none;

    if (user == 'u')userMask = fs::perms::owner_all;
    else if (user == 'g')userMask = fs::perms::group_all;
    else if (user == 'o')userMask = fs::perms::others_all;

    bool read = false;
    bool write = false;
    bool execute = false;
    for(const auto element : permissionToChange){
        if(element == 'w')write = true;
        else if(element == 'r')read = true;
        else if(element == 'x')execute = true;
    }
    if(user == 'u'){
        if(read) permissionsToAdd |= fs::perms::owner_read;
        if(write) permissionsToAdd |= fs::perms::owner_write;
        if(execute) permissionsToAdd |= fs::perms::owner_exec;
    }
    else if(user == 'g'){
        if(read) permissionsToAdd |= fs::perms::group_read;
        if(write) permissionsToAdd |= fs::perms::group_write;
        if(execute) permissionsToAdd |= fs::perms::group_exec;
    }
    else if(user == 'o'){
        if(read) permissionsToAdd |= fs::perms::others_read;
        if(write) permissionsToAdd |= fs::perms::others_write;
        if(execute) permissionsToAdd |= fs::perms::others_exec;
    }
    currentPerms = (currentPerms & ~userMask) | permissionsToAdd;
    fs::permissions(filePath, currentPerms);
}

ChmodCommand::ChmodCommand(FilesInformation& fi) : filesInformation(fi){}