#ifndef Resaver_H
#define Resaver_H

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Resaver {
private:
	string temp_path="";
	vector <string> paths;

public:

	void processLogic();
	void open—onductor();
	string getTnpPath() { return temp_path; }

};


#endif