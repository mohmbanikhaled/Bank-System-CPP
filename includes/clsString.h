#pragma once
#pragma warning(disable : 4996)
#include <iostream>
#include <string>
#include <cctype>
#include <vector>
using namespace std;

class clsString {
public:
	static string upperFirstLetterOfEachWord(string str) {
		string s = str;
		if (s[0] != ' ')
			s[0] = toupper(s[0]);
		for (int i = 1; i < str.length(); i++) {
			if (s[i] != ' ' && s[i - 1] == ' ') {
				s[i] = toupper(s[i]);
			}
		}
		return s;
	}
	static string lowerFirstLetterOfEachWord(string str) {
		string s = str;
		if (s[0] != ' ')
			s[0] = tolower(s[0]);
		for (int i = 1; i < str.length(); i++) {
			if (s[i] != ' ' && s[i - 1] == ' ') {
				s[i] = tolower(s[i]);
			}
		}
		return s;
	}
	static string upperAllString(string str) {
		string s = str;
		for (int i = 0; i < s.length(); i++) {
			s[i] = toupper(s[i]);
		}
		return s;
	}
	static string lowerAllString(string str) {
		string s = str;
		for (int i = 0; i < s.length(); i++) {
			s[i] = tolower(s[i]);
		}
		return s;
	}
	static char  InvertLetterCase(char char1) {
		return isupper(char1) ? tolower(char1) : toupper(char1);
	}
	static string  InvertAllLettersCase(string S1) {
		for (int i = 0; i < S1.length(); i++)
		{
			S1[i] = InvertLetterCase(S1[i]);
		}
		return S1;
	}
	static int counterLetters(string str) {
		int counter = 0;
		for (int i = 0; i < str.length(); i++) {
			if (isalpha(str[i])) {
				counter++;
			}
		}
		return counter;
	}
	static int counterNumbers(string str) {
		int counter = 0;
		for (int i = 0; i < str.length(); i++) {
			if (isdigit(str[i])) {
				counter++;
			}
		}
		return counter;
	}
	static int CountCapitalLetters(string S1) {
		int Counter = 0;
		for (int i = 0; i < S1.length(); i++) {
			if (isupper(S1[i]))
				Counter++;

		}

		return Counter;
	}
	static int  CountSmallLetters(string S1) {
		int Counter = 0;
		for (int i = 0; i < S1.length(); i++) {
			if (islower(S1[i]))
				Counter++;

		}
		return Counter;
	}
	static vector<string> split(string s, string seperator) {
		vector<string>v;
		string word = "";
		int x = seperator.length();
		int l = 0, r = s.find(seperator);
		while (true) {	
			word = s.substr(l, r-l);
			v.push_back(word);
			s.replace(l, r + x, "");
			r = s.find(seperator);
			if (r == string::npos)
				break;
		}
		v.push_back(s.substr(l));
		return v;
	}
	static string joinString(vector<string>s, string seperator) {
		string str = s[0];
		for (int i = 1; i < s.size();i++) {
			str += seperator;
			str += s[i];
		}
		return str;
	}
};

