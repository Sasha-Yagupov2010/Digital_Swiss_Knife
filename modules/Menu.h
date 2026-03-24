#ifndef Menu_H
#define Menu_H

#include <iostream>
#include <vector>

#include "Resaver.h"


using namespace std;

class Menu {
protected:
	bool run_flag = false;
	vector<string> input_commands = {
		"менеджер буфера", 
		"менеджер автосохранения", 
		"менеджер распределения файлов",
		"менеджер передачи файлов",
		"менеджер сниппетов"
	};
	Resaver myresaver;


public:
	bool isLogicRun() { return run_flag; }
	string getUserCommand();

	void startMenu() { run_flag = true;}
	void stopLogic() { run_flag = false; }
	void processLogic();

	void runBuferMenager();
	void runBackupMenager();
	void runTransferMenager();
	void runSnippetMenager();
	void runResaveMenager();

	void drawCommandList();
	void runCommand(string);
	void autoUpdate();

};

#endif // !Menu_H

