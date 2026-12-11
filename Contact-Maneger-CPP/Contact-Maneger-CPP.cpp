#include<iostream>
#include<fstream>
#include<sstream>
#include<vector>
#include<string>
#include<algorithm>

using namespace std;

const string fileName = "data.txt";

void createFile() {
	ifstream fin(fileName);
	if (!fin) {
		ofstream fout(fileName);
		fout << "Name,Phone,Address\n";
		fout.close();
	}
	fin.close();
}

void parsLine(const string& line, string& name, string& phone, string& address) {
	stringstream ss(line);
	getline(ss, name, ',');
	getline(ss, phone, ',');
	getline(ss, address);
}

void createContact() {
	string name, checkPhone, address;
	cout << "Enter Name: ";
	getline(cin, name);
	if (name == "")
	{
		cout << "\nPlease enter a valid name.\n";
		return;
	}
	cout << "Enter Phone: ";
	getline(cin, checkPhone);
	ifstream fin(fileName);
	string line;
	while (getline(fin, line))
	{
		string oldName, oldPhone, oldAddress;
		parsLine(line, oldName, oldPhone, oldAddress);
		if (checkPhone == oldPhone)
		{
			fin.close();
			cout << "\nThis phone number already exists.\n";
			return;
		}
	}
	fin.close();
	cout << "Enter Address: ";
	getline(cin, address);
	ofstream fout(fileName, ios::app);
	fout << name << "," << checkPhone << "," << address << "\n";
	fout.close();


	cout << "\nContact added successfully!\n\n";


}

void showContact()
{
	ifstream fin(fileName);
	string line;
	getline(fin, line);
	bool found = false;
	int count = 0;
	while (getline(fin, line)) {

		string name, phone, address;
		parsLine(line, name, phone, address);
		cout << "\n------------------------------\n";
		cout << "Name    : " << name << endl;
		cout << "Phone   : " << phone << endl;
		cout << "Address : " << address << endl;
		cout << "------------------------------\n";
		found = true;
		count++;

	}
	cout << "\nTotal Contacts: " << count << "\n";
	if (!found) {
		cout << "No contacts found.\n";
	}
	cout << "\n";
	fin.close();
}


void searchContact()
{
	string searchName;
	cout << "Enter Name to Search: ";
	getline(cin, searchName);
	ifstream fin(fileName);
	string line;
	getline(fin, line);
	while (getline(fin, line))
	{
		string name, phone, address;
		parsLine(line, name, phone, address);
		if (searchName == name)
		{
			cout << "\n------------------------------\n";
			cout << "Name    : " << name << endl;
			cout << "Phone   : " << phone << endl;
			cout << "Address : " << address << endl;
			cout << "------------------------------\n\n";
			fin.close();
			return;
		}
	}
	fin.close();
	cout << "\nNo contact found with this name.\n\n";
}

void updateContact()
{
	string phoneSearch;
	cout << "Enter Phone Number to Update: ";
	getline(cin, phoneSearch);
	ifstream fin(fileName);
	vector<string>rows;
	string line;
	bool updated = false;
	bool found = false;
	bool phoneError = false;
	getline(fin, line);
	rows.push_back(line);
	while (getline(fin, line))
	{
		string name, phone, address;
		parsLine(line, name, phone, address);
		if (phone == phoneSearch)
		{
			found = true;
			string prePhone = phoneSearch;
			cout << "\nWhat would you like to update?\n";
			cout << "1. Change Name\n";
			cout << "2. Change Phone\n";
			cout << "3. Change Address\n";
			cout << "\nEnter Choice: ";
			int choice;
			cin >> choice;
			cin.ignore();
			switch (choice)
			{
			case 1:
			{
				cout << "Enter New Name: ";
				getline(cin, name);
				updated = true;
				break;
			}
			case 2:
			{
				cout << "Enter New Phone: ";
				getline(cin, phone);
				ifstream fin_check(fileName);
				string checkLine;
				getline(fin_check, checkLine);
				bool phoneExists = false;
				while (getline(fin_check, checkLine))
				{
					string oldName, oldPhone, oldAddress;
					parsLine(checkLine, oldName, oldPhone, oldAddress);
					if (oldPhone == phone && phone != phoneSearch)
					{
						phoneExists = true;
					}
				}
				fin_check.close();
				if (phoneExists == true)
				{
					phone = prePhone;
					phoneError = true;
				}
				else
					updated = true;
				break;
			}
			case 3:
			{
				cout << "Enter New Address: ";
				getline(cin, address);
				updated = true;
				break;
			}
			default:break;
			}
		}
		rows.push_back(name + "," + phone + "," + address);
	}
	fin.close();
	ofstream fout(fileName);
	for (const string& row : rows)
		fout << row << "\n";
	fout.close();
	if (!found)
		cout << "\nContact not found.\n\n";
	else if (updated)
		cout << "\nContact updated successfully!\n\n";
	else if (phoneError)
		cout << "\nThis phone number already exists.\n\n";
	else
		cout << "\nInvalid choice. Please try again.\n\n";
}

void deleteContact()
{
	string phoneSearch;
	cout << "Enter Phone Number to Delete: ";
	getline(cin, phoneSearch);
	ifstream fin(fileName);
	vector<string>rows;
	string line;
	bool deleted = false;
	getline(fin, line);
	rows.push_back(line);
	while (getline(fin, line))
	{
		string name, phone, address;
		parsLine(line, name, phone, address);
		if (phone == phoneSearch)
		{
			deleted = true;
			continue;
		}
		rows.push_back(line);

	}
	fin.close();
	ofstream fout(fileName);
	for (const string& row : rows)
		fout << row << "\n";
	fout.close();
	if (deleted)
		cout << "\nContact deleted successfully!\n\n";
	else
		cout << "\nContact not found.\n\n";

}

void sortContact()
{
	ifstream fin(fileName);
	string line;
	getline(fin, line);
	vector<string>rows;
	rows.push_back(line);
	while (getline(fin, line))
	{
		rows.push_back(line);
	}
	fin.close();
	sort(rows.begin() + 1, rows.end(), [](const string& a, const string& b)
		{
			string nameA, phoneA, addressA;
			string nameB, phoneB, addressB;
			parsLine(a, nameA, phoneA, addressA);
			parsLine(b, nameB, phoneB, addressB);
			return nameA < nameB;

		});
	ofstream fout(fileName);
	for (const string& row : rows)
		fout << row << "\n";
	fout.close();
	cout << "\nContacts sorted successfully!\n\n";

}

void showMenu()
{
	cout << "\n========== Contact Management ==========\n";
	cout << "1. Add Contact\n";
	cout << "2. Show All Contacts\n";
	cout << "3. Search Contact\n";
	cout << "4. Update Contact\n";
	cout << "5. Delete Contact\n";
	cout << "6. Sort Contacts\n";
	cout << "7. Exit\n";
	cout << "========================================\n";
	cout << "Enter Choice: ";
}

int main()
{
	createFile();
	while (true)
	{
		showMenu();
		int choice;
		cin >> choice;
		cin.ignore();
		switch (choice)
		{
		case 1:createContact();break;
		case 2:showContact();break;
		case 3:searchContact();break;
		case 4:updateContact();break;
		case 5:deleteContact();break;
		case 6:sortContact();break;
		case 7: cout << "\nThank you for using Contact Management System!\n"; return  0;
			cout << "\nInvalid choice. Please try again.\n\n";

		}
	}
	return 0;

}