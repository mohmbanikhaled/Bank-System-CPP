#pragma once
#pragma warning(disable : 4996)
#include <iostream>
#include "clsScreen.h";
#include "clsCurrency.h";
#include "clsValidate.h";
using namespace std;

class clsCurrencyExchangeScreen : public clsScreen , clsCurrency{
private:
	static void PrintCurrencyRecordLine(clsCurrency Currency) {
		cout << "| " << setw(30) << left << Currency.getCountryName();
		cout << "| " << setw(15) << left << Currency.getCurrencyCode();
		cout << "| " << setw(45) << left << Currency.getCurrencyName();
		cout << "| " << setw(10) << left << Currency.getRate();
	}
	static void viewCurrencyList() {
		system("cls");
		viewScreenHeader("Currency List");
		viewInfo();
		cout << "| " << setw(30) << left << "Country Name";
		cout << "| " << setw(15) << left << "Currency Code";
		cout << "| " << setw(45) << left << "Currency Name";
		cout << "| " << setw(10) << left << "Rate";
		cout << endl;
		vector<clsCurrency>v = loadAllCurrenciesToVector();
		for (clsCurrency C : v) {
			PrintCurrencyRecordLine(C);
			cout << endl;
		}
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back To Currency Exchange..";
		system("pause>0");
		viewCurrencyExchangeScreen();
	}
	static void viewFindCurrency() {
		system("cls");
		viewScreenHeader("Find Currency");
		viewInfo();
		int x = clsValidate::readIntNumberBetween(1, 2, "Find Currency By : [1] Country Name | [2] Currency Code : ");
		if (x == 1) {
			string country = clsValidate::readString("\nEnter Country Name : ");
			while (!isCountryExist(country)) {
				cout << "Country Dosn't Exist\n";
				country = clsValidate::readString("Enter Country Name : ");
			}
			clsCurrency C = findByCountry(country);
			C.print();
		}
		else {
			string code = clsValidate::readString("Enter Currency Code : ");
			while (!isCurrencyExist(code)) {
				cout << "Country Dosn't Exist\n";
				code = clsValidate::readString("Enter Country Name : ");
			}
			clsCurrency C = findByCountry(code);
			C.print();
		}
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back To Currency Exchange..";
		system("pause>0");
		viewCurrencyExchangeScreen();
	}
	static void viewUpdateCurrency() {
		system("cls");
		viewScreenHeader("Find Currency");
		viewInfo();
		int x = clsValidate::readIntNumberBetween(1, 2, "Find Currency By : [1] Country Name | [2] Currency Code : ");
		clsCurrency C;
		if (x == 1) {
			string country = clsValidate::readString("\nEnter Country Name : ");
			while (!isCountryExist(country)) {
				cout << "Country Dosn't Exist\n";
				country = clsValidate::readString("Enter Country Name : ");
			}
			C = findByCountry(country);
			C.print();
		}
		else {
			string code = clsValidate::readString("\nEnter Currency Code : ");
			while (!isCurrencyExist(code)) {
				cout << "Country Dosn't Exist\n";
				code = clsValidate::readString("Enter Country Name : ");
			}
			C = findByCountry(code);
			C.print();
		}
		double newRate = clsValidate::readDblNumber("Enter New Rate : ");
		C.updateRate(newRate);
		C.update(C);
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back To Currency Exchange..";
		system("pause>0");
		viewCurrencyExchangeScreen();
	}
	static void viewCurrencyCalculatorScreen() {
		system("cls");
		viewScreenHeader("Find Currency");
		viewInfo();
		clsCurrency C1, C2;
		string C1code = clsValidate::readString("\nEnter Country 1 code : ");
		C1 = findByCode(C1code);
		string C2code = clsValidate::readString("\nEnter Country 2 code : ");
		C2 = findByCode(C2code);
		cout << "\n--------------------------------------------------\n";
		cout << "Convert From : " << C1.getCountryName() << endl;
		cout << "To : " << C2.getCountryName() << endl;
		cout << C1.getCountryName() << " Rate Is : " << C1.getRate() << endl;
		cout << C2.getCountryName() << " Rate Is : " << C2.getRate() << endl;
		cout << "\n--------------------------------------------------\n";
		double amount = clsValidate::readDblNumber("\nEnter The Amount You Want To Convert : ");
		double newAmount = amount * C1.getRate() * C2.getRate();
		cout << endl;
		cout << amount << " " << C1code << " = " << newAmount << " " << C2code;
		cout << "\n================================================================================\n";
		cout << "Press Any Key To Go Back To Currency Exchange..";
		system("pause>0");
		viewCurrencyExchangeScreen();
	}
	static void selector(int x) {
		switch (x) {
		case 1:
			viewCurrencyList();
			break;
		case 2:
			viewFindCurrency();
			break;
		case 3:
			viewUpdateCurrency();
			break;
		case 4:
			viewCurrencyCalculatorScreen();
			break;
		case 5:
			//Do Nothing
			break;
		default :
			cout << "d";
			break;
		}
	}
public:
	static void viewCurrencyExchangeScreen() {
		system("cls");
		viewScreenHeader("Currency Exchange");
		viewInfo();
		viewOption("Currencies List", 1);
		viewOption("Find Currency", 2);
		viewOption("Update Rate", 3);
		viewOption("Currency Calculator", 4);
		viewOption("Main Menu", 5);
		cout << "\n================================================================================\n";
		int x;
		string str = "Choose What Do You Want To Do? Between 1 And 5 : ";
		x = clsValidate::readIntNumberBetween(1, 5, str);
		selector(x);
	}
};

