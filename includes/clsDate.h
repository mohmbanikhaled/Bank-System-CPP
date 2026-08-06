#pragma once
#pragma warning(disable : 4996)
#include <iostream>
#include <string>
#include "clsString.h"
using namespace std;

class clsDate{
private:
	int year;
	int month;
	int day;
public:
	clsDate() {
		time_t t = time(0);
		tm* now = localtime(&t);
		year = now->tm_year + 1900;
		month = now->tm_mon + 1;
		day = now->tm_mday;
	}
	clsDate(int y, int m, int d) {
		year = y;
		month = m;
		day = d;
	}
	clsDate(string D) {
		vector<string>v = clsString::split(D, "/");
		day = stoi(v[0]);
		month = stoi(v[1]);
		year = stoi(v[2]);
	}
	clsDate(int dOFy,int year) {
		month = 1;
		while (dOFy > monthLength(month, year)) {
			dOFy -= monthLength(month, year);
			month++;
		}
		day = dOFy;
	}
	clsDate(clsDate &d) {
		year = d.getYear();
		month = d.getMonth();
		day = d.getDay();
	}
	void setDate() {
		time_t t = time(0);
		tm* now = localtime(&t);
		year = now->tm_year + 1900;
		month = now->tm_mon + 1;
		day = now->tm_mday;
	}
	void setDate(int y, int m, int d) {
		year = y;
		month = m;
		day = d;
	}
	void setDate(string D) {
		vector<string>v = clsString::split(D, "/");
		day = stoi(v[0]);
		month = stoi(v[1]);
		year = stoi(v[2]);
	}
	void setDate(int dOFy, int year) {
		month = 1;
		while (dOFy > monthLength(month, year)) {
			dOFy -= monthLength(month, year);
			month++;
		}
		day = dOFy;
	}
	void setDay(int x) {
		day = x;
	}
	int getDay() {
		return day;
	}
	void setMonth(int x) {
		month = x;
	}
	int getMonth() {
		return month;
	}
	void setYear(int x) {
		year = x;
	}
	int getYear() {
		return year;
	}
	string dateToString() {
		string str;
		str += to_string(day);
		str += "/";
		str += to_string(month);
		str += "/";
		str += to_string(year);
		return str;
	}
	void print() {
		cout << dateToString();
	}
	static bool isLeapYear(int year) {
		return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
	}
	static int monthLength(int m,int y) {
		int lenght;
		if (m == 2) {
			return (isLeapYear(y)) ? 29 : 28;
		}
		else if (m == 4 || m == 6 || m == 9 || m == 11)
			return 30;

		return 31;
 	}
	bool isDateValid() {
		if (day <= 0 || day > monthLength(month, year))
			return false;
		return true;
	}
	int numberOfDaysInTheYear() {
		return (year % 4 == 0) ? 366 : 365;
	}
	static string MonthShortName(short MonthNumber)
	{
		string Months[12] = { "Jan", "Feb", "Mar","Apr", "May", "Jun","Jul", "Aug", "Sep","Oct", "Nov", "Dec"
		};

		return (Months[MonthNumber - 1]);
	}
	static string DayShortName(short DayOfWeekOrder)
	{
		string arrDayNames[] = { "Sun","Mon","Tue","Wed","Thu","Fri","Sat" };

		return arrDayNames[DayOfWeekOrder];

	}
	static short DayOfWeekOrder(short Day, short Month, short Year)
	{
		short a, y, m;
		a = (14 - Month) / 12;
		y = Year - a;
		m = Month + (12 * a) - 2;
		// Gregorian:
		//0:sun, 1:Mon, 2:Tue...etc
		return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
	}
	static void PrintMonthCalendar(short Month, short Year)
	{
		int NumberOfDays;

		// Index of the day from 0 to 6
		int current = DayOfWeekOrder(1, Month, Year);

		NumberOfDays = monthLength(Month, Year);

		// Print the current month name
		printf("\n  _______________%s_______________\n\n",
			MonthShortName(Month).c_str());

		// Print the columns
		printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");

		// Print appropriate spaces
		int i;
		for (i = 0; i < current; i++)
			printf("     ");

		for (int j = 1; j <= NumberOfDays; j++)
		{
			printf("%5d", j);


			if (++i == 7)
			{
				i = 0;
				printf("\n");
			}
		}

		printf("\n  _________________________________\n");

	}
	void PrintYearCalendar()
	{
		printf("\n  _________________________________\n\n");
		printf("           Calendar - %d\n", year);
		printf("  _________________________________\n");


		for (int i = 1; i <= 12; i++)
		{
			PrintMonthCalendar(i, year);
		}

		return;
	}
	void addDays(int numOfDays) {
		while (numOfDays--) {
			day++;
			if (day >= monthLength(month, year)) {
				day = 1;
				month++;
			}
			if (month > 12) {
				month = 1;
				year++;
			}
		}
	}
	void subtractDays(int numOfDays) {
		while (numOfDays--) {
			day--;
			if (day == 0) {
				month--;
				if (month == 0) {
					month = 12;
					year--;
				}
				day = monthLength(month, year);
			}
		}
	}
	static bool isDate1BeforeDate2(clsDate d1, clsDate d2) {
		if (d1.year < d2.year) {
			return true;
		}
		else if (d1.year == d2.year) {
			if (d1.month < d2.month) {
				return true;
			}
			else if (d1.month == d2.month) {
				if (d1.day < d2.day) {
					return true;
				}
				else {
					return false;
				}
			}
			else {
				return false;
			}
		}
		else {
			return false;
		}
	}
	static bool isEquel(clsDate d1, clsDate d2) {
		if (d1.year == d2.year && d1.month == d2.month && d1.day == d2.day)
			return true;
		return false;
	}
	static void  SwapDates(clsDate& Date1, clsDate& Date2)
	{

		clsDate TempDate;
		TempDate = Date1;
		Date1 = Date2;
		Date2 = TempDate;

	}
	static int diffrenceInDays(clsDate d1, clsDate d2) {
		if (!clsDate::isDate1BeforeDate2(d1, d2)) {
			SwapDates(d1, d2);
		}
		clsDate D(d1);
		int counter = 0;
		while (!isEquel(D, d2)) {
			D.addDays(1);
			counter++;
		}
		return counter;
	}
	static string getCurrentDate() {
		time_t t = time(0);
		tm* now = localtime(&t);
		clsDate d;
		string str = d.dateToString();
		str += " - ";
		str += to_string(now->tm_hour) + ":";
		str += to_string(now->tm_min) + ":";
		str += to_string(now->tm_sec);
		return str;
	}
};

