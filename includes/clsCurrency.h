#pragma once
#pragma warning(disable :4996)
#include <iostream>
#include <fstream>
#include "clsString.h";
using namespace std;

class clsCurrency {
private:
	string countryName;
	string currencyCode;
	string currencyName;
	double rate;
	static clsCurrency convertLineToCurrency(string line, string seperator = "#//#") {
		vector<string>v = clsString::split(line, seperator);
		clsCurrency C(v[0],v[1],v[2],stod(v[3]));
		return C;
	}
	static string convertCurrencyToLine(clsCurrency C, string seperator = "#//#") {
		string str = C.countryName + seperator + C.currencyCode + seperator + C.currencyName + seperator + to_string(C.rate);
		return str;
	}
	static void refreashFile(vector<clsCurrency> v) {
		fstream myFile;
		myFile.open("C:\\Users\\PC\\source\\repos\\oopProjects\\DataBase\\Currencies.txt", ios::out);
		if (myFile.is_open()) {
			for (int i = 0; i < v.size(); i++) {
				myFile << convertCurrencyToLine(v[i]) << endl;
			}
			myFile.close();
		}
	}
protected:
	static vector<clsCurrency> loadAllCurrenciesToVector() {
		fstream myFile;
		myFile.open("C:\\Users\\PC\\source\\repos\\oopProjects\\DataBase\\Currencies.txt", ios::in);
		vector<clsCurrency>v;
		if (myFile.is_open()) {
			string line;
			while (getline(myFile, line)) {
				clsCurrency C = convertLineToCurrency(line);
				v.push_back(C);
			}
			myFile.close();
		}
		return v;
	}
public:
	clsCurrency(string country, string code, string name, double r) {
		countryName = country;
		currencyCode = code;
		currencyName = name;
		rate = r;
	}
	clsCurrency() {}
	string getCountryName() {
		return countryName;
	}
	string getCurrencyName() {
		return currencyName;
	}
	string getCurrencyCode() {
		return currencyCode;
	}
	double getRate() {
		return rate;
	}
	void update(clsCurrency C) {
		vector<clsCurrency>v = loadAllCurrenciesToVector();
		for (int i = 0; i < v.size();i++) {
			if (v[i].currencyCode == C.currencyCode) 
				v[i] = C;
		}
		refreashFile(v);
	}
	void updateRate(double newRate) {
		rate = newRate;
	}
	void updateRateByCountry(string country, double newRate) {
		clsCurrency C = findByCountry(country);
		C.rate = newRate;
		update(C);
	}
	void updateRateByCode(string code, double newRate) {
		clsCurrency C = findByCode(code);
		C.rate = newRate;
		update(C);
	}
	static clsCurrency findByCountry(string country) {
		vector<clsCurrency>v = loadAllCurrenciesToVector();
		for (int i = 0; i < v.size(); i++) {
			if (v[i].countryName == country)
				return v[i];
		}
		return v[0];
	}
	static bool isCountryExist(string country) {
		vector<clsCurrency>v = loadAllCurrenciesToVector();
		for (int i = 0; i < v.size(); i++) {
			if (v[i].countryName == country)
				return true;
		}
		return false;
	}
	static clsCurrency findByCode(string code) {
		vector<clsCurrency>v = loadAllCurrenciesToVector();
		for (int i = 0; i < v.size(); i++) {
			if (v[i].currencyCode == code)
				return v[i];
		}
		return v[0];
	}
	static bool isCurrencyExist(string code) {
		vector<clsCurrency>v = loadAllCurrenciesToVector();
		for (int i = 0; i < v.size(); i++) {
			if (v[i].currencyCode == code)
				return true;
		}
		return false;
	}
	void print() {
		cout << "Country Name : " << countryName <<endl;
		cout << "Currency Code : " << currencyCode << endl;
		cout << "Currency Name : " << currencyName << endl;
		cout << "Currency Rate : " << rate << endl;
	}
};

