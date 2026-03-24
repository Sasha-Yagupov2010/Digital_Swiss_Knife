#include "filelogic.h"
#include <algorithm>

bool Filelogic::createFolder(const std::string& path, const std::string& foldername) {
    std::string fullpath = path + "/" + foldername;
    return CreateDirectoryA(fullpath.c_str(), NULL) || GetLastError() == ERROR_ALREADY_EXISTS;
}

std::vector<std::string> Filelogic::getFilesInFolder(const std::string& folderPath) {
    std::vector<std::string> files;

    // Формируем путь для поиска (все файлы)
    std::string searchPath = folderPath + "/*.*";

    WIN32_FIND_DATAA findFileData;
    HANDLE hFind = FindFirstFileA(searchPath.c_str(), &findFileData);

    if (hFind == INVALID_HANDLE_VALUE) {
        // Папка не найдена или ошибка доступа
        return files;
    }

    do {
        // Пропускаем текущую и родительскую директории
        if (strcmp(findFileData.cFileName, ".") == 0 ||
            strcmp(findFileData.cFileName, "..") == 0) {
            continue;
        }

        // Проверяем, является ли элемент файлом (не директорией)
        if (!(findFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            files.push_back(findFileData.cFileName);
        }

    } while (FindNextFileA(hFind, &findFileData) != 0);

    FindClose(hFind);
    return files;
}



bool Filelogic::rebase_to(const std::string& folder, const std::string& folderName, const std::string& format) {

    // Создаем путь к целевой папке
    std::string targetFolderPath = folder + "/" + folderName;

    // Ищем файлы в исходной папке (folder)
    std::string searchPath = folder + "/*.*";

    WIN32_FIND_DATAA findFileData;
    HANDLE hFind = FindFirstFileA(searchPath.c_str(), &findFileData);

    if (hFind == INVALID_HANDLE_VALUE) {
        return false;
    }

    bool filesMoved = false;

    do {
        // Пропускаем текущую и родительскую директории
        if (strcmp(findFileData.cFileName, ".") == 0 ||
            strcmp(findFileData.cFileName, "..") == 0) {
            continue;
        }

        // Пропускаем саму папку folderName, чтобы не пытаться переместить ее
        if (strcmp(findFileData.cFileName, folderName.c_str()) == 0 &&
            (findFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            continue;
        }

        // Проверяем, является ли элемент файлом (не директорией)
        if (!(findFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            std::string fileName = findFileData.cFileName;

            // Проверяем наличие точки в имени файла
            size_t dotPos = fileName.find_last_of(".");
            if (dotPos != std::string::npos) {
                std::string thisformat = fileName.substr(dotPos);

                // Приводим к нижнему регистру для сравнения
                std::transform(thisformat.begin(), thisformat.end(),
                    thisformat.begin(), ::tolower);

                std::string formatLower = format;
                std::transform(formatLower.begin(), formatLower.end(),
                    formatLower.begin(), ::tolower);

                if (thisformat == formatLower) {
                    // Полный путь к исходному файлу
                    std::string sourceFile = folder + "/" + fileName;

                    // Переносим файл в целевую папку
                    if (moveFileToFolder(sourceFile, targetFolderPath)) {
                        std::cout << fileName << " - OK" << std::endl;
                        filesMoved = true;
                    }
                    else {
                        std::cout << fileName << " - ERROR" << std::endl;
                    }
                }
            }
        }

    } while (FindNextFileA(hFind, &findFileData) != 0);

    FindClose(hFind);

    return filesMoved;
}


bool Filelogic::moveFileToFolder(const std::string& sourceFilePath,
    const std::string& targetFolder) {

    // Проверяем существование исходного файла
    DWORD attributes = GetFileAttributesA(sourceFilePath.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        return false;
    }

    // Извлекаем имя файла из полного пути
    std::string fileName = sourceFilePath.substr(sourceFilePath.find_last_of("\\/") + 1);

    // Формируем полный путь назначения
    std::string targetPath = targetFolder;

    // Добавляем разделитель если нужно
    if (targetPath.back() != '\\' && targetPath.back() != '/') {
        targetPath += "/";
    }
    targetPath += fileName;

    // Проверяем существование целевой папки
    DWORD targetAttrib = GetFileAttributesA(targetFolder.c_str());
    if (targetAttrib == INVALID_FILE_ATTRIBUTES || !(targetAttrib & FILE_ATTRIBUTE_DIRECTORY)) {
        return false;
    }

    // Переносим файл
    if (MoveFileA(sourceFilePath.c_str(), targetPath.c_str())) {
        return true;
    }

    // Если не удалось перенести, пробуем скопировать и удалить оригинал
    if (CopyFileA(sourceFilePath.c_str(), targetPath.c_str(), FALSE)) {
        DeleteFileA(sourceFilePath.c_str());
        return true;
    }

    return false;
}