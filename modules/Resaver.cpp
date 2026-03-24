#include "Resaver.h"


void Resaver::processLogic() {
	string command;
	string path,format;

	cout << "выбери действие: директория - д или другое - о" << endl;
	cin >> command;

	if (command == "д") {
		cout << "выбери директорию" << endl;
		path = getTmpPath();
	}
	else 
		{
		cout << "1 - добавить в автозагрузку" << endl;
		cin >> command;
		if (command == "1") {
			cin >> path >> format;
			addToAutoupdate(path, format);
		}
	}

}

string Resaver::getTmpPath() {
	string path;
	cin >> path;

	return path;
}

void Resaver::addToAutoupdate(string pth, string frmt) {

}

void Resaver::openСonductor(string& path) {

}

void Resaver::autoUpdate() {}