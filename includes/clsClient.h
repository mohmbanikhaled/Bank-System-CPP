#pragma once
#pragma warning(disable : 4996)
#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include "clsPerson.h";
#include "clsString.h";
#include "clsValidate.h";
using namespace std;

class clsClient : public clsPerson{
private:
	enum enMode{EmptyMode = 0,UpdateMode = 1};
	enMode mode;
	string accountNumber;
	string pinCode;
	double accountBalance;
	bool markedForDelete = false;

	string convertClientToLine(string seperator = "-*/#&#/*-") {
		string str = FirstName + seperator + LastName + seperator + to_string(Age) + seperator + Email + seperator + Phone + seperator + accountNumber + seperator + pinCode + seperator + to_string(AccountBalance);
		return str;
	}
	
public:
	clsClient(enMode m = EmptyMode, string an = "undifined", string pc = "undifined", double ab = -1, string fn = "undifined", string ln = "undifined", string e = "undifined", string p = "undifined", int a = -1) :
		clsPerson(fn, ln, e, p, a) {
		mode = m;
		accountNumber = an;
		accountBalance = ab;
		pinCode = pc;
		markedForDelete = false;
	}
	clsClient(string line,string seperator = "-*/#&#/*-") {
		vector<string>v = clsString::split(line,seperator);
		FirstName = v[0];
		LastName = v[1];
		Age = stoi(v[2]);
		Phone = v[4];
		Email = v[3];
		accountNumber = v[5];
		pinCode = v[6];
		AccountBalance = stod(v[7]);
		markedForDelete = false;
	}
	bool isEmpty() {
		return (mode == enMode::EmptyMode);
	}
	void setAccountNumber(string s) {
		accountNumber = s;
	}
	string getAccountNumber() {
		return accountNumber;
	}
	__declspec(property(get = getAccountNumber, put = setAccountNumber))string AccountNumber;
	void setPinCode(string s) {
		pinCode = s;
	}
	string getPinCode() {
		return pinCode;
	}
	__declspec(property(get = getPinCode, put = setPinCode))string PinCode;
	void setAccountBalance(double s) {
		accountBalance = s;
	}
	double getAccountBalance() {
		return accountBalance;
	}
	__declspec(property(get = getAccountBalance, put = setAccountBalance))double AccountBalance;
	void printClientCard() {
		cout << "\nClient Card";
		cout << "\nFirst Name : " << FirstName;
		cout << "\nLast Name : " << LastName;
		cout << "\nFull Name : " << FullName;
		cout << "\nAge : " << Age;
		cout << "\nPhone Number : " << Phone;
		cout << "\nEmail : " << Email;
		cout << "\nAccount Number : " << AccountNumber;
		cout << "\nPin Code : " << pinCode;
		cout << "\nAccount Balance : " << AccountBalance;
		cout << "\n--------------------------\n";
	}
	void printSmallClientCard() {
		cout << "\nClient Card";
		cout << "\nFull Name : " << FullName;
		cout << "\nAccount Number : " << AccountNumber;
		cout << "\nAccount Balance : " << AccountBalance;
		cout << "\n--------------------------\n";
	}
	void readClientInfo() {
		FirstName = clsValidate::readString("\nEnter FirstName: ");
		LastName = clsValidate::readString("\nEnter LastName: ");
		Age = clsValidate::readIntNumber("\nEnter Age : ");
		Email = clsValidate::readString("\nEnter Email: ");
		Phone = clsValidate::readString("\nEnter Phone Number : ");
		string AN = clsValidate::readString("\nEnter Account Number : ");
		while (isClientFound(AN)) {
			cout << "\nClient Number already exists , please try again";
			AN = clsValidate::readString("\nEnter Account Number : ");
		}
		AccountNumber = AN;
		PinCode = clsValidate::readString("\nEnter Pin Code : ");
		AccountBalance = clsValidate::readDblNumber("\nEnter Account Balance : ");
	}
	static void addClient() {
		clsClient C;
		C.readClientInfo();
		fstream myFile;
		myFile.open("C:\\Users\\PC\\source\\repos\\oopProjects\\DataBase\\BankClients.txt", ios::app);
		if (myFile.is_open()) {
			myFile << C.convertClientToLine() << endl;
			myFile.close();
		}
	}
	static clsClient find(string aNum) {
		fstream myFile;
		clsClient client;
		myFile.open("C:\\Users\\PC\\source\\repos\\oopProjects\\DataBase\\BankClients.txt", ios::in);
		if (myFile.is_open()) {
			string line;
			while (getline(myFile, line)) {
				clsClient C(line);
				if (C.AccountNumber == aNum)
					return C;
			}
			myFile.close();
		}
		return client;
	}
	static bool isClientFound(string aNum, string PC = "Undifined") {
		bool f = false;
		fstream myFile;
		clsClient client;
		myFile.open("C:\\Users\\PC\\source\\repos\\oopProjects\\DataBase\\BankClients.txt", ios::in);
		if (myFile.is_open()) {
			string line;
			while (getline(myFile, line)) {
				clsClient C(line);
				if (C.AccountNumber == aNum && (C.PinCode == PC || PC == "Undifined"))
					f = true;
			}
			myFile.close();
		}
		return f;
	}
	static void updateClient() {
		string aNum = clsValidate::readString("\nPlease Enter The Client Account Number : ");
		while (!isClientFound(aNum)) {
			aNum = clsValidate::readString("\nClient Not Found , Please try Again : ");
		}
		clsClient C = clsClient::find(aNum);
		C.printClientCard();
		char c = clsValidate::readChar("\nAre You Sure You Want To Update This CLient Info [Y -> YES | N -> NO]");
		if (c == 'y' || c == 'Y') {
			C.readClientInfo();
			cout << "\nNew Client Info : ";
			C.printClientCard();
			vector<clsClient>v = C.loadAllClientsIntoVector();
			for (int i = 0; i < v.size(); i++) {
				if (v[i].AccountNumber == aNum)
					v[i] = C;
			}
			C.loadAllClientToFile(v);
		}
		cout << "Client Updated Succsessfully";
	}
	static void deleteClient() {
		string aNum = clsValidate::readString("\nPlease Enter The Client Account Number : ");
		while (!isClientFound(aNum)) {
			aNum = clsValidate::readString("\nClient Not Found , Please try Again : ");
		}
		clsClient C = clsClient::find(aNum);
		C.printClientCard();
		char c = clsValidate::readChar("\nAre You Sure You Want To Delete This CLient Info [Y -> YES | N -> NO]");
		if (c == 'y' || c == 'Y') {
			vector<clsClient>v = C.loadAllClientsIntoVector();
			for (int i = 0; i < v.size(); i++) {
				if (v[i].AccountNumber == aNum)
					v[i].markedForDelete = true;
			}
			C.loadAllClientToFile(v);
		}
		cout << "Client Deleted Succsessfully";
	}
	static void showClientList() {
		clsClient C;
		vector<clsClient>clients = C.loadAllClientsIntoVector();
		cout << "\n\n";
		cout << "| " << setw(15) << left << "Account Number";
		cout << "| " << setw(30) << left << "Full Name";
		cout << "| " << setw(3) << left << "Age";
		cout << "| " << setw(12) << left << "Phone";
		cout << "| " << setw(30) << left << "Email";
		cout << "| " << setw(10) << left << "Pin Code";
		cout << "| " << setw(12) << left << "Account Balance";
		cout << endl;
		for (clsClient Client : clients) {
			cout << "| " << setw(15) << left << Client.AccountNumber;
			cout << "| " << setw(30) << left << Client.FullName;
			cout << "| " << setw(3) << left << Client.Age;
			cout << "| " << setw(12) << left << Client.Phone;
			cout << "| " << setw(30) << left << Client.Email;
			cout << "| " << setw(10) << left << Client.PinCode;
			cout << "| " << setw(12) << left << Client.AccountBalance;
			cout << "\n";
		}
	}
	static void showCLientLog() {
		fstream myFile;
		myFile.open("C:\\Users\\PC\\source\\repos\\oopProjects\\DataBase\\clientLog.txt", ios::in);
		if (myFile.is_open()) {
			cout << "\n\n";
			cout << "| " << setw(25) << left << "Date";
			cout << "| " << setw(15) << left << "Account Number";
			cout << "| " << setw(30) << left << "Full Name";
			cout << "| " << setw(10) << left << "Pin Code";
			cout << "| " << setw(12) << left << "Account Balance\n";
			string line;
			while (getline(myFile, line)) {
				vector<string>v = clsString::split(line, "<(#!#)>");
				cout << "| " << setw(25) << left << v[0];
				cout << "| " << setw(15) << left << v[6];
				string fullname = v[1] + " " + v[2];
				cout << "| " << setw(30) << left << fullname;
				cout << "| " << setw(10) << left << v[7];
				cout << "| " << setw(12) << left << v[8];
				cout << endl;
			}
			myFile.close();
		}
	}
	static double showTotalBalances() {
		clsClient C;
		vector<clsClient>clients = C.loadAllClientsIntoVector();
		double sum = 0;
		for (clsClient Client : clients) {
			sum += Client.AccountBalance;
		}
		return sum;
	}
	static vector<clsClient> loadAllClientsIntoVector() {
		vector<clsClient>v;
		fstream myFile;
		myFile.open("C:\\Users\\PC\\source\\repos\\oopProjects\\DataBase\\BankClients.txt", ios::in);
		if (myFile.is_open()) {
			string line;
			while (getline(myFile, line)) {
				clsClient C(line, "-*/#&#/*-");
				v.push_back(C);
			}
			myFile.close();
		}
		return v;
	}
	static void loadAllClientToFile(vector<clsClient>v) {
		fstream myFile;
		myFile.open("C:\\Users\\PC\\source\\repos\\oopProjects\\DataBase\\BankClients.txt", ios::out);
		if (myFile.is_open()) {
			for (clsClient C : v) {
				if (!C.markedForDelete)
					myFile << C.convertClientToLine() << endl;
			}
			myFile.close();
		}
	}
	static void addToLog(clsClient C, string seperator = "<(#!#)>") {
		fstream myFile;
		myFile.open("C:\\Users\\PC\\source\\repos\\oopProjects\\DataBase\\clientLog.txt", ios::app);
		if (myFile.is_open()) {
			myFile << clsDate::getCurrentDate() << seperator << C.convertClientToLine(seperator) << endl;
			myFile.close();
		}
	}
};

