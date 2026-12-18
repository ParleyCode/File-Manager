#include "CommandHandler.h"
#include "../DirectoryManager/DirectoryManager.h"
#include "../ConsoleUI/ConsoleUI.h"
#include "../FileManager/FileManager.h"
#include "../Commands/Commands.h"
#include <filesystem>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

void CommandHandler::isCommandValid(std::string command,std::vector<std::string>& arguments) {
    std::unordered_map<std::string,std::function<void(std::vector<std::string>&)>> allCommands = {

        //Print Working Directory
    {"pwd", [this](std::vector<std::string>& arguments){directoryManager.printWorkingDirectory(*this, arguments);}},
        //Change Directory
        {"cd", [this](std::vector<std::string>& arguments) {directoryManager.changeDirectory(arguments);}},
        //Clear Screen
        {"clear", [this](std::vector<std::string>& arguments){consoleCommands.clearScreen();}},
        //Make Directory
        {"mkdir", [this](std::vector<std::string>& arguments){this->directoryManager.makeDirectory(arguments);}},
        //Remove Directory
        {"rmdir", [this](std::vector<std::string>& arguments){directoryManager.removeDirectory(arguments);}},
        //Remove Files
        {"rm", [this](std::vector<std::string>& arguments){fileManager.removeFile(arguments);}},
        //Touch Files
        {"touch", [this](std::vector<std::string>& arguments){fileManager.touchFiles(arguments);}},
        //Local Storage
        {"ls", [this](std::vector<std::string>& arguments){directoryManager.localStorage(arguments);}},
        //Move Command
        {"mv", [this](std::vector<std::string>& arguments){MoveCommand moveCommand(filesInformation); moveCommand.move(arguments);}},
        //Copy Command
        {"cp", [this](std::vector<std::string>& arguments){CopyCommand copyCommand(filesInformation); copyCommand.copy(arguments);}},
        //Exit Command
        {"exit", [](std::vector<std::string>& arguments){exit(0);}},
        //Echo Command
        {"echo", [this](std::vector<std::string>& arguments){this->consoleCommands.echo(arguments);}},
        //Cat Command
        {"cat", [this](std::vector<std::string>& arguments){this->consoleCommands.cat(arguments);}},
        //Rename Files
        {"rename", [this](std::vector<std::string>& arguments){this->fileManager.renameFiles(arguments);}},
        //Stat Command
        {"stat", [this](std::vector<std::string>& arguments){StatCommand statCommand(filesInformation); statCommand.chooseOperation(arguments);}},
        //Word Count Command
        {"wc", [this](std::vector<std::string>& arguments){WordCount wordCount(filesInformation); wordCount.outputResult(arguments);}},
        //Head Command
        {"head", [this](std::vector<std::string>& arguments){HeadCommand headCommand(filesInformation); headCommand.headCommand(arguments);}},
        //Tail Command
        {"tail", [this](std::vector<std::string>& arguments){TailCommand tailCommand(filesInformation); tailCommand.tailCommand(arguments);}},
        //Tree Command
        {"tree", [this](std::vector<std::string>& arguments)
            {TreeCommand treeCommand(filesInformation); 
            fs::path currentPath = filesInformation. getCurrentPath();
            fs::path currentFilePath = currentPath / arguments[0];
            int directoryAmount = 0;
            int filesAmount = 0;
            std::string tab = "│";
            std::cout << currentFilePath.filename().string() << "\n";
            treeCommand.showTree(currentFilePath, tab, directoryAmount, filesAmount);
            std::cout << "\nDirectories amount: " << directoryAmount << " files amount: " << filesAmount << "\n";}},
        //Find Command
        {"find", [this](std::vector<std::string>& arguments){
            FindCommand findCommand(filesInformation);
            static fs::path initialPath = "/home/nikita";
            std::string findableFile = arguments[0];
            fs::path finalPath;
            findCommand.findInDirectory(initialPath, findableFile,finalPath);
            if(finalPath.empty()){
            std::cout << "No such file or directory " << findableFile << "\n";
            }
            else if(fs::is_directory(finalPath)){
                std::cout << finalPath.string() << "\n";
                findCommand.showDirectoryStorage(finalPath);
            }
            else{
            std::cout << finalPath.string() << "\n";    
            }
        }},
        {"du", [this](std::vector<std::string>& arguments){
            DiskUsage diskUsage(filesInformation);
            fs::path currentPath = filesInformation.getCurrentPath();
            fs::path filePath = currentPath / arguments[0];
            if(!fs::exists(filePath)){
                std::cout << "du: failed to show disk usage: unknown path for : " << filePath.string() << "\n";
                return;
            }
            int globalFolderSize = 0;
            diskUsage.recursiveCheck(filePath, globalFolderSize, 0);
        }},
        {"grep", [this](std::vector<std::string>& arguments){GrepCommand grepCommand(filesInformation); grepCommand.chooseCommand(arguments);}},
        {"df", [this](std::vector<std::string>& arguments){DiskFree diskFree(filesInformation); diskFree.chooseCommand(arguments);}},
        {"chmod", [this](std::vector<std::string>& arguments){ChmodCommand chmodCommand(filesInformation); chmodCommand.chooseMode(arguments);}}
    };

    if (allCommands.find(command) != allCommands.end()) {
        allCommands.at(command)(arguments);
    }
    else{
        std::cout << "Unknown command for '"<< command << "'" << "\n";
    }
}

CommandHandler::CommandHandler(DirectoryManager& dm, FileManager& fm, ConsoleCommands& cc, FilesInformation& fi) 
: directoryManager(dm),  consoleCommands(cc), fileManager(fm), filesInformation(fi){}

