#ifndef FILELOGIC_H
#define FILELOGIC_H

#include <windows.h>
#include <iostream>
#include <string>
#include <vector>

class Filelogic {
public:
    bool createFolder(const std::string& path, const std::string& foldername);

    std::vector<std::string> getFilesInFolder(const std::string& folderPath);

    bool rebase_to(const std::string& folderPath, const std::string& folderName, const std::string& format);
    bool moveFileToFolder(const std::string& sourceFilePath, const std::string& targetFolder);
};

#endif