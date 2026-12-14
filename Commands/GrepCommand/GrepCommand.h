#pragma once

#include "../../FilesInformation.h"
#include <cstddef>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <cctype>
#include <variant>
#include <vector>

struct GrepOptions;

class GrepCommand{
private:
    FilesInformation& filesinformation;
    fs::path currentPath = filesinformation.getCurrentPath();
public:

    void chooseCommand(std::vector<std::string>& arguments);
    void invertedSearch(std::string& fileName, std::string& searchSubString, GrepOptions& options);
    void searchCommand(std::string& fileName, std::string& searchSubString, GrepOptions& options);

    GrepCommand(FilesInformation& fi);
};

struct GrepOptions{
    bool ignoreRegistre = false;
    bool showLineNumber = false;
    bool showMatchedLinesAmount = false;
};