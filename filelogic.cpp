#include "filelogic.h"

bool Filelogic::createFolder(const string& path, const string& foldername) {
	string fullpath = path + "/" + foldername;
	return CreateDirectoryA(fullpath.c_str(), NULL) || GetLastError() == ERROR_ALREADY_EXISTS;
}


