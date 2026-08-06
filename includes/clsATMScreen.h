#pragma once
#pragma warning(disable : 4996)
#include <iostream>
#include "clsScreen.h";
#include "clsValidate.h";
#include "clsTransaction.h";
#include "clsDate.h";
using namespace std;

class clsATMScreen : public clsScreen{
private:
	static void refreash() {
		vector<clsClient>v = clsClient::loadAllClientsIntoVector();
		for (int i = 0; i < v.size(); i++) {
			if (v[i].AccountNumber == currentClient.AccountNumber)
				v[i] = currentClient;
		}
		clsClient::loadAllClientToFile(v);
	}
	static void checkBalence() {
		system("cls");
		viewScreenHeader("Check Balence");
		viewATMInfo();
		cout << "You Balence Is : " << currentClient.AccountBalance << endl;
		cout << "Press Any Key To Go Back..\n\n";
		system("pause>0");
		viewATMMainMenu();
	}
	static void withdrawScreen() {
		system("cls");
		viewScreenHeader("Withdraw");
		viewATMInfo();
		cout << "You Balence Is : " << currentClient.AccountBalance << endl;
		double x = clsValidate::readDblNumberBetween(1, currentClient.AccountBalance, "\nHow Much Do You Want To Withdraw : ", "\nYou Dont Have That Much");
		char c;
		cout << "Are You Sure You Want To Withdraw " << x << " From Your Account? [Y -> yes | N -> no] : ";
		cin >> c;
		if (c == 'y' || c == 'Y') {
			currentClient.AccountBalance -= x;
			refreash();
			clsDate d;
			clsTransaction::addWithdrawRecordToFile(x, currentClient, d);
			cout << "You Have Successfully Withdraw " << x << " From Your Balence\n";
			cout << "Your Account Balence is : " << currentClient.AccountBalance << endl;
		}
		cout << "Press Any Key To Go Back..\n\n";
		system("pause>0");
		viewATMMainMenu();
	}
	static void depositScreen() {
		system("cls");
		viewScreenHeader("Deposit");
		viewATMInfo();
		cout << "You Balence Is : " << currentClient.AccountBalance << endl;
		double x = clsValidate::readDblNumberBetween(1,100000, "\nHow Much Do You Want To Deposit : ");
		char c;
		cout << "Are You Sure You Want To Deposit " << x << " To Your Account? [Y -> yes | N -> no] : ";
		cin >> c;
		if (c == 'y' || c == 'Y') {
			currentClient.AccountBalance += x;
			refreash();
			clsDate d;
			clsTransaction::addDepositRecordToFile(x, currentClient, d);
			cout << "You Have Successfully Deposit " << x << " To Your Balence\n";
		}
		cout << "Your Account Balence is : " << currentClient.AccountBalance << endl;
		cout << "Press Any Key To Go Back..\n\n";
		system("pause>0");
		viewATMMainMenu();
	}
	static void selector(int x) {
		switch (x) {
		case 1:
			withdrawScreen();
			break;
		case 2:
			depositScreen();
			break;
		case 3:
			checkBalence();
			break;
		case 4:
			//do nothing
			break;
		degault:
			cout << "d";
			break;
		}
	}
public:
	static void viewATMMainMenu() {
		system("cls");
		viewScreenHeader("ATM Main Menu");
		viewATMInfo();
		viewOption("Withdraw", 1);
		viewOption("Deposite", 2);
		viewOption("Check Balence", 3);
		viewOption("Log Out", 4);
		int x = clsValidate::readIntNumberBetween(1, 4, "\nEnter What Do You Want To Choose : ");
		selector(x);
	}
};

