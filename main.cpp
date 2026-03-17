#include <iostream>
#include <cstdlib>
#include "modules/Menu.h"
#include "modules/Sys.h"
using namespace std;

Menu menu;
Sys sys;

int main() {
	setlocale(LC_ALL, "Russian"); 
	system("chcp 1251"); 

	cout << "настройка запуска..."<<endl;

	menu.startMenu();

	while (menu.isLogicRun()) {
		menu.processLogic();
		sys.clearScreen();
		//menu.stopLogic();
	}
	return 0;
}