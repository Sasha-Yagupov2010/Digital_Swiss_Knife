#ifndef Menu_H
#define Menu_H

#include <iostream>
using namespace std;

class Menu {
protected:
	bool run_flag = false;

public:
	bool isLogicRun() { return run_flag; }

	void startMenu() { run_flag = true;}
	void stopLogic() { run_flag = false; }
	void processLogic();

};

#endif // !Menu_H

