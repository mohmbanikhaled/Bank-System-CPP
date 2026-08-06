#pragma once
#pragma warning(disable : 4996)
#include <iostream>
#include "clsScreen.h";
#include "clsUser.h";
#include "clsValidate.h";
//#include "clsMainMenuScreen.h";
using namespace std;

class clsMainMenuScreen;

class clsMangeUserScreen : public clsScreen{
public :
	static void viewManageUserScreen() {
		system("cls");
		viewScreenHeader("Manage Users");
		viewInfo();
		viewOption("Show Users List", 1);
		viewOption("Add New User", 2);
		viewOption("Delete User", 3);
		viewOption("Update User", 4);
		viewOption("Find User", 5);
		viewOption("Main Menu", 6);
		cout << "\n================================================================================\n";
		int x = clsValidate::readIntNumberBetween(1, 6, "Choose An Option : ", "Numbwe Should Be From 1 To 6");
		manageUserSelector(x);
	}
	void voidViewManageUserScreen() {
		viewManageUserScreen();
	}
private:
	static void showUserListScreen() {
		system("cls");
		viewScreenHeader("User List");
		viewInfo();
		clsUser::showUserList();
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back...";
		system("pause>0");
		viewManageUserScreen();
	}
	static void addNewUserScreen() {
		system("cls");
		viewScreenHeader("Add New User");
		viewInfo();
		clsUser user;
		user.readUserInfo();
		clsUser::addNewUser(user);
		cout << "\n================================================================================\n";
		cout << "New User Has Been Add Successfully.\n";
		cout << "Press Any Key To Go Back...";
		system("pause>0");
		viewManageUserScreen();
	}
	static void findUserScreen() {
		system("cls");
		viewScreenHeader("Add New User");
		viewInfo();
		string UN = clsValidate::readString("Enter User Name Please : ");
		while (!clsUser::isUserFound(UN)) {
			cout << "User Is Not Found ,Please Try agin..";
			string UN = clsValidate::readString("Enter User Name Please : ");
		}
		clsUser user = clsUser::findUser(UN);
		user.printUserInfo();
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back...";
		system("pause>0");
		viewManageUserScreen();
	}
	static void deleteUserScreen() {
		system("cls");
		viewScreenHeader("Delete User");
		viewInfo();
		string UN = clsValidate::readString("Enter User Name Please : ");
		while (!clsUser::isUserFound(UN)) {
			cout << "User Is Not Found ,Please Try agin..";
			string UN = clsValidate::readString("Enter User Name Please : ");
		}
		clsUser user = clsUser::findUser(UN);
		user.printUserInfo();
		char c = clsValidate::readChar("Are You Sure You Want To Delete This User [Y -> yes | N -> No] : ");
		if (c == 'y' || c == 'Y') {
			clsUser::deleteUser(UN);
			cout << "User Has Been Deleted Successfully..\n";
		}
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back...";
		system("pause>0");
		viewManageUserScreen();
	}
	static void updateUserScreen() {
		system("cls");
		viewScreenHeader("Update User");
		viewInfo();
		string UN = clsValidate::readString("Enter User Name Please : ");
		while (!clsUser::isUserFound(UN)) {
			cout << "User Is Not Found ,Please Try agin..";
			string UN = clsValidate::readString("Enter User Name Please : ");
		}
		clsUser user = clsUser::findUser(UN);
		user.printUserInfo();
		char c = clsValidate::readChar("Are You Sure You Want To Delete This User [Y -> yes | N -> No] : ");
		if (c == 'y' || c == 'Y') {
			clsUser newUser;
			newUser.readUserInfo();
			clsUser::updateUser(UN,newUser);
			cout << "User Has Been Deleted Successfully..\n";
		}
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back...";
		system("pause>0");
		viewManageUserScreen();
	}
	static void manageUserSelector(int x) {
		switch (x) {
		case 1:
			showUserListScreen();
			break;
		case 2:
			addNewUserScreen();
			break;
		case 3:
			deleteUserScreen();
			break;
		case 4:
			updateUserScreen();
			break;
		case 5:
			findUserScreen();
			break;
		case 6:
			//do nothing cuz main menu will handle it
			break;
		default:
			cout << "d";
			break;

		}
	}
};

