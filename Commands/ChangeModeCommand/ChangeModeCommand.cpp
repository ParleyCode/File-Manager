#include "ChangeModeCommand.h"
#include <cstddef>
#include <filesystem>
#include <string>

void ChmodCommand::chooseMode(std::vector<std::string> &arguments){
    std::string argument = arguments[0];
    fs::path filePath = currentPath / arguments[1];
    if(argument.size() != 3){
        std::cout << "chmod: failed to procced: unknown amount of information.\n";
        return;
    }
    if(argument[0] <= '7' && argument[0] >= '0'){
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
            if(argument.find_first_not_of("ugoa+-=rwx") != std::string::npos){
                for(size_t i = 0; i < argument.size();){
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
                }
            }
            else{std::cout << "chmod: error to change permissions: unknown format for " << argument << "\n"; return;}
}}

void ChmodCommand::integerParse(std::string &stringPerms, fs::path filePath){
    std::string ownerPerms;
    std::string groupPerms;
    std::string otherPerms;
    for(const auto c : stringPerms){
        if(ownerPerms.empty()){ownerPerms = c; permissionGroup owner; enterPerms(c, owner); owner.group = 'u'; changePermissions(filePath, owner);}
        else if(groupPerms.empty()){groupPerms = c; permissionGroup group; enterPerms(c, group); group.group = 'g'; changePermissions(filePath, group);}
        else if(otherPerms.empty()){otherPerms = c; permissionGroup others; enterPerms(c, others); others.group = 'o'; changePermissions(filePath, others);}
    }
}


void ChmodCommand::changePermissions(fs::path filePath, permissionGroup &group){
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
void ChmodCommand::enterPerms(char perms, permissionGroup &group){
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

ChmodCommand::ChmodCommand(FilesInformation& fi) : filesInformation(fi){}