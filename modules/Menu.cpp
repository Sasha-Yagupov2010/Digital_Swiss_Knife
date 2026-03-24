#include "Menu.h"

void Menu::processLogic() {
	cout << "Меню: "<<endl;

	drawCommandList();
	string command = getUserCommand();
	runCommand(command);
}

void Menu::drawCommandList() {
	for (int i = 0; i < input_commands.size(); i++) {
		cout << i + 1 << " - " << input_commands[i] << endl;
	}
	cout <<"в - выйти"<< endl;
}

string Menu::getUserCommand() {
	string input_line;
	cin >> input_line;

	return input_line;
}

void Menu::runCommand(string command) {
	if (command == "1") { runBuferMenager(); }
	else if (command == "2") { runBackupMenager(); }
	else if (command == "3") { runResaveMenager(); }
	else if (command == "4") { runTransferMenager(); }
	else if (command == "5") { runSnippetMenager(); }
	else if (command == "в") { stopLogic(); }
	else {cout << "ошибка ввода" << endl;}

}


void Menu::runResaveMenager() {
	myresaver.processLogic();
}

void Menu::runBuferMenager() {}

void Menu::runBackupMenager() {}

void Menu::runTransferMenager() {}

void Menu::runSnippetMenager() {}
