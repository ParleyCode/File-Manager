#include "ChangeModeCommand.h"
#include <cstddef>
#include <filesystem>
#include <string>

void ChmodCommand::chooseMode(std::vector<std::string> &arguments){
    std::string argument = arguments[0];
    fs::path filePath = currentPath / arguments[1];
    if(argument[0] <= '7' && argument[0] >= '0'){
        for(const char c : argument){
            if(c >= '0' && c <= '7'){}
            else{
                std::cout << "chmod: error to change permissions: unknown format for " << argument << "\n";
                return;
            }
        }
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