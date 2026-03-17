#ifndef Menu_H
#define Menu_H

#include <iostream>
#include <vector>

using namespace std;

class Menu {
protected:
	bool run_flag = false;
	vector<string> input_commands = {
		"менеджер буфера", 
		"менеджер автосохранения", 
		"менеджер передачи файлов",
		"менеджер сниппетов"
	};


public:
	bool isLogicRun() { return run_flag; }

	void startMenu() { run_flag = true;}
	void stopLogic() { run_flag = false; }
	void processLogic();

	void runBuferMenager();
	void runBackupMenager();
	void runTransferMenager();
	void runSnippetMenager();

	void drawCommandList();
	void runCommand(string);
	string getUserCommand();

};

#endif // !Menu_H

