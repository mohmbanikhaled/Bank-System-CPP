#pragma once
#pragma warning(disable : 4996)
#include <iostream>
#include <iomanip>
#include <vector>
#include "clsValidate.h";
#include "Global.h";
#include "clsDate.h";
using namespace std;

class clsScreen {
public:
	static void viewScreenHeader(string message) {
		int x = ((80 - message.length()) / 2 + message.length());
		cout << "================================================================================";
		cout << "\n" << setw(x) << right << message;
		cout << "\n================================================================================\n";
	}
	static void viewOption(string optionName, int count) {
		cout << "\n[" << count << "] " << optionName << ".";
	}
	static void viewInfo() {
		clsDate date;
		cout << "User : " << currentUser.UserName << endl;
		cout << "Date : ";
		date.print();
		cout << endl;
		cout << "--------------------------------------------------------------------------------\n";
	}
	static void viewATMInfo() {
		clsDate date;
		cout << "Client : " << currentClient.FullName << endl;
		cout << "Date : ";
		date.print();
		cout << endl;
		cout << "--------------------------------------------------------------------------------\n";
	}
};

