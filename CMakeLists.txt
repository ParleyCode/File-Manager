cmake_minimum_required(VERSION 3.16)

project(FileManager LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(FileManager
    main.cpp
    FileManager/FileManager.cpp
    FileManager/FileManager.h
    DirectoryManager/DirectoryManager.cpp
    DirectoryManager/DirectoryManager.h
    ConsoleUI/ConsoleUI.cpp
    ConsoleUI/ConsoleUI.h
    CommandHandler/CommandHandler.cpp
    CommandHandler/CommandHandler.h
    ConsoleCommands/ConsoleCommands.cpp
    ConsoleCommands/ConsoleCommands.h
    Commands/Commands.h
    Commands/MoveCommand/MoveCommand.h
    Commands/MoveCommand/MoveCommand.cpp
    Commands/CopyCommand/CopyCommand.h
    Commands/CopyCommand/CopyCommand.cpp
    Commands/StatCommand/StatCommand.h
    Commands/StatCommand/StatCommand.cpp
    Commands/wordCountCommand/WordCount.h
    Commands/wordCountCommand/WordCount.cpp
    Commands/HeadCommand/HeadCommand.h
    Commands/HeadCommand/HeadCommand.cpp
    Commands/TailCommand/TailCommand.h
    Commands/TailCommand/TailCommand.cpp
    Commands/TreeCommand/TreeCommand.h
    Commands/TreeCommand/TreeCommand.cpp
    Commands/FindCommand/FindCommand.cpp
    Commands/FindCommand/FindCommand.h
    Commands/DiskUsageCommand/DiskUsageCommand.cpp
    Commands/DiskUsageCommand/DiskUsageCommand.h
    Commands/GrepCommand/GrepCommand.cpp
    Commands/GrepCommand/GrepCommand.h
    Commands/DiskFreeCommand/DiskFreeCommand.cpp
    Commands/DiskFreeCommand/DiskFreeCommand.h
    Commands/ChangeModeCommand/ChangeModeCommand.cpp
    Commands/ChangeModeCommand/ChangeModeCommand.h
    FilesInformation.h
)