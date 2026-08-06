#pragma once
#pragma warning(disable : 4996)
#include <iostream>
using namespace std;

class clsPerson{
private:
	string firstName;
	string lastName;
	string email;
	string phone;
	int age;
public:
	clsPerson(string fn = "undifined", string ln = "undifined", string e = "undifined", string p = "undifined", int a = -1) {
		firstName = fn;
		lastName = ln;
		email = e;
		phone = p;
		age = a;
	}
	void setFirstName(string s) {
		firstName = s;
	}
	string getFirstName() {
		return firstName;
	}
	__declspec(property(get = getFirstName, put = setFirstName))string FirstName;
	void setLastName(string s) {
		lastName = s;
	}
	string getLastName() {
		return lastName;
	}
	__declspec(property(get = getLastName, put = setLastName))string LastName;
	void setFullName(string fn, string ln) {
		firstName = fn;
		lastName = ln;
	}
	string getFullName() {
		return (firstName + '-' + lastName);
	}
	__declspec(property(get = getFullName, put = setFullName))string FullName;
	void setEmail(string s) {
		email = s;
	}
	string getEmail() {
		return email;
	}
	__declspec(property(get = getEmail, put = setEmail))string Email;
	void setPhone(string s) {
		phone = s;
	}
	string getPhone() {
		return phone;
	}
	__declspec(property(get = getPhone, put = setPhone))string Phone;
	void setAge(int s) {
		age = s;
	}
	int getAge() {
		return age;
	}
	__declspec(property(get = getAge, put = setAge))int Age;
};

