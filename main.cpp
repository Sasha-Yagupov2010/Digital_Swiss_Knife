#include <iostream>
#include <cstdlib>
#include "modules/Menu.h"

using namespace std;

Menu menu;

int main() {
	setlocale(LC_ALL, "Russian"); 
	system("chcp 1251"); 

	cout << "настройка запуска..."<<endl;

	menu.startMenu();

	while (menu.isLogicRun()) {
		menu.processLogic();
		//menu.stopLogic();
	}
	return 0;
}