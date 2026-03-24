#include <iostream>
#include <string>
#include <cstdlib>

using namespace std;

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