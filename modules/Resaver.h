#ifndef Resaver_H
#define Resaver_H

#include <iostream>
#include <vector>
#include <algorithm>
#include <windows.h>
#include <shlobj.h>



using namespace std;

class Resaver {
private:
	string temp_path="";
	vector<pair<string, string>> update_vector;

public:

	void processLogic();

	void open—onductor(string&);
	string getTmpPath(); 

	void addToAutoupdate(string, string);
	void autoUpdate();

};


#endif