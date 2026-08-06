#pragma once
#include <iostream>
#include "clsValidate.h";
#include "clsString.h";
#include "clsScreen.h";
#include "clsClient.h";
#include "clsMangeUserScreen.h";
#include "clsUser.h";
#include "Global.h";
#include "logInRegister.h";
#include "clsTransaction.h";
#include "clsCurrencyExchangeScreen.h";
#include <iomanip>
#include <vector>

class clsMangeUserScreen;

using namespace std;
class clsMainMenuScreen : public clsScreen {
private:
	enum enOptions { ShowClientList = 1, AddNewClient, DeleteClient, UpdateClientInfo, FindClient, Transactions, ManageUsers,LogInRegister,CurrencyExchange,ShowClientLog,LogOut };
	static void mainMenuOptions(string permissions = "11111111111") {
		int count = 1;
		string options[11] = { "Show Client List", "Add New Client","Delete Client","Update Client Info","Find Client","Transactions","Manage Users","LogIn Register","Currency Exchange","Show Client Log","Log Out"};
		vector<int>newOptions;
		for (int i = 0; i < 11; i++) {
			if (permissions[i] == '1') {
				viewOption(options[i], count);
				count++;
				newOptions.push_back(i + 1);
			}
		}
		cout << "\n================================================================================\n";
		int x;
		string str = "Choose What Do You Want To Do? Between 1 And " + to_string(count - 1) + " : ";
		x = clsValidate::readIntNumberBetween(1, (count - 1), str);
		mainMenuSelector(enOptions(newOptions[x - 1]));
	}
	static void transactionsScreen() {
		system("cls");
		viewScreenHeader("Transactions");
		viewInfo();
		viewOption("Deposit", 1);
		viewOption("Withdraw", 2);
		viewOption("Total Balences", 3);
		viewOption("Transfer", 4);
		viewOption("Deposit Log", 5);
		viewOption("Withdraw Log", 6);
		viewOption("Transfer Log", 7);
		viewOption("Main Menu", 8);
		cout << "\n================================================================================\n";
		int x;
		string str = "Choose What Do You Want To Do? Between 1 And 8 : ";
		x = clsValidate::readIntNumberBetween(1, 8, str);
		transactionsSelector(x);
	}
	static void depositScreen() {
		system("cls");
		viewScreenHeader("Deposit");
		viewInfo();
		clsTransaction::deposit();
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back..";
		system("pause>0");
		transactionsScreen();
	}
	static void withdrawScreen() {
		system("cls");
		viewScreenHeader("Withdraw");
		viewInfo();
		clsTransaction::withdraw();
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back..";
		system("pause>0");
		transactionsScreen();
	}
	static void transferScreen() {
		system("cls");
		viewScreenHeader("Transfer");
		viewInfo();
		clsTransaction::transfer();
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back..";
		system("pause>0");
		transactionsScreen();
	}
	static void viewDepositLog() {
		system("cls");
		viewScreenHeader("Deposit Log");
		viewInfo();
		clsTransaction::printAllDepositRecords();
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back..";
		system("pause>0");
		transactionsScreen();
	}
	static void viewWithdrawLog() {
		system("cls");
		viewScreenHeader("Withdraw Log");
		viewInfo();
		clsTransaction::printAllWithdrawRecords();
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back..";
		system("pause>0");
		transactionsScreen();
	}
	static void viewTransferLog() {
		system("cls");
		viewScreenHeader("Transfer Log");
		viewInfo();
		clsTransaction::printAllTransferRecords();
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back..";
		system("pause>0");
		transactionsScreen();
	}
	static void totalBalencesScreen() {
		system("cls");
		viewScreenHeader("Total Balences");
		viewInfo();
		cout << "Total Balences : " << clsClient::showTotalBalances();
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back..";
		system("pause>0");
		transactionsScreen();
	}
	static void transactionsSelector(int x) {
		switch (x) {
		case 1:
			depositScreen();
			break;
		case 2:
			withdrawScreen();
			break;
		case 3:
			totalBalencesScreen();
			break;
		case 4:
			transferScreen();
			break;
		case 5:
			viewDepositLog();
			break;
		case 6:
			viewWithdrawLog();
			break;
		case 7:
			viewTransferLog();
			break;
		case 8:
			viewMainMenu();
			break;
		default:
			cout << "d";
			break;
		}
	}
	static void showManageUserScreen() {
		clsMangeUserScreen::viewManageUserScreen();
		viewMainMenu();
	}
	static void loginRegisterScreen() {
		system("cls");
		viewScreenHeader("LogIn Resiter");
		viewInfo();
		clsLogInRegister::showLogInRegister();
		cout << "Press Any Key To Go Back..";
		system("pause>0");
		viewMainMenu();
	}
	static void currencyExchange() {
		clsCurrencyExchangeScreen::viewCurrencyExchangeScreen();
		viewMainMenu();
	}
	static void mainMenuSelector(enOptions C) {
		switch (C) {
		case ShowClientList:
			showClientListScreen();
			break;
		case AddNewClient:
			addClientScreen();
			break;
		case DeleteClient:
			deleteClientScreen();
			break;
		case UpdateClientInfo:
			updateClientScreen();
			break;
		case FindClient:
			findClientScreen();
			break;
		case Transactions:
			transactionsScreen();
			break;
		case ManageUsers:
			showManageUserScreen();
			break;
		case LogOut:
			logOutScreen();
			break;
		case LogInRegister:
			loginRegisterScreen();
			break;
		case CurrencyExchange:
			currencyExchange();
			break;
		case ShowClientLog:
			showClientLogScreen();
			break;
		defualt:
			cout << "d";
			break;
		}
	}
	static void showClientListScreen() {
		system("cls");
		viewScreenHeader("Client List");
		viewInfo();
		clsClient::showClientList();
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back..";
		system("pause>0");
		viewMainMenu();
	}
	static void addClientScreen() {
		system("cls");
		viewScreenHeader("Add Client");
		viewInfo();
		clsClient::addClient();
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back..";
		system("pause>0");
		viewMainMenu();
	}
	static void deleteClientScreen() {
		system("cls");
		viewScreenHeader("Delete Client");
		viewInfo();
		clsClient::deleteClient();
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back..";
		system("pause>0");
		viewMainMenu();
	}
	static void updateClientScreen() {
		system("cls");
		viewScreenHeader("Update Client");
		viewInfo();
		clsClient::updateClient();
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back..";
		system("pause>0");
		viewMainMenu();
	}
	static void findClientScreen() {
		system("cls");
		viewScreenHeader("Find Client");
		viewInfo();
		string aNum = clsValidate::readString("Enter The Account Number Of The Client You Want To Find : ");
		while (!clsClient::isClientFound(aNum)) {
			cout << "Client Not Found ,Please Try Again..\n";
			aNum = clsValidate::readString("Enter The Account Number Of The Client You Want To Find : ");
		}
		clsClient C = clsClient::find(aNum);
		C.printClientCard();
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back..";
		system("pause>0");
		viewMainMenu();
	}
	static void logOutScreen() {
		currentUser = clsUser::findUser("", "");
	}
	static void showClientLogScreen() {
		system("cls");
		viewScreenHeader("Client Log");
		viewATMInfo();
		clsClient::showCLientLog();
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back..";
		system("pause>0");
		viewMainMenu();
	}
public:
	static void viewMainMenu() {
		system("cls");
		viewScreenHeader("Main Menu");
		viewInfo();
		mainMenuOptions(currentUser.Permissions);
	}
};