#include <iostream>
#include <string>
#include <cstdlib>
#include <windows.h>
using namespace std;

bool createFolder(const string& path, const string& foldername) {
	string fullpath = path + "/" + foldername;
	return CreateDirectoryA(fullpath.c_str(), NULL) || GetLastError() == ERROR_ALREADY_EXISTS;
}

void resave(int argc, char* argv[]) {
	if (argc == 6) {
		if (strcmp(argv[2], "-f") == 0) {
			string path = argv[3];
			string format = argv[4];
			string foldername = argv[5];

			cout << "Путь: " << path << endl;
			cout << "Формат: " << format << endl;
			cout << "Папка с вашими файлами: " << foldername << endl;

			createFolder(path, foldername);
		}
		else {
			cout << "Некорректный параметр после -f" << endl;
		}
	}
	else {cout << "Некорректное количество параметров для resave" << endl;}
}


int main(int argc, char* argv[]) {
	setlocale(LC_ALL, "Russian"); 
	system("chcp 1251"); 

	if (argc < 2) {
		cout << "Использование: mydsw <команда> [параметры] " << endl;
		return 1;
	}

	string command = argv[1];


	if (command == "resave") {
		cout << "сортируем по папкам все файлы с разрешением" << endl;
		resave(argc, argv);
	}
	else if (command == "info") {
		cout << "resave - сортирует по папкам все файлы с разрешением" << endl;
		cout << "info - информация о коммандах" << endl;
	}
	else {
		cout << "нет комманды, используйте info для просмотра списка доступных комманд" << endl;
	}
	

	return 0;
}