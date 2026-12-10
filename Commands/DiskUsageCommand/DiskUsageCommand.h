#include "../../FilesInformation.h"
#include <filesystem>

class DiskUsage{
private:
    FilesInformation& filesInformation;
public:
    void recursiveCheck(fs::path path, int& globalFolderSize, int recursiveEntry);
    DiskUsage(FilesInformation& fi);
};