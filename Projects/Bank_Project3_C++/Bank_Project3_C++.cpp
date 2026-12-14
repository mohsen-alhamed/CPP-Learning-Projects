#include <iostream>
#include <cstdlib>
#include <vector>
#include <time.h>
#include <cctype>
#include <ctime>
#include <string>
#include <fstream>
#include <iomanip>
#include <algorithm>
using namespace std;

const string clientFileName = "Clients_Data_Record.txt";

const string userFileName = "Users.txt";

//after this line everything belongs to the client:

short MenuScreenOption()
{
	short numberOfOption = 0;
	cin >> numberOfOption;
	return numberOfOption;
}

string enterAccountNumber(string message)
{
	string accountNumber;
	cout << message;
	cin >> accountNumber;
	return accountNumber;
}

struct sClient
{
	string accountNumber;
	string pinCode;
	string name;
	string phone;
	double accountBalance = 0;
	bool markForDelete = false;
};

string convertRecordToLine(sClient client, string seperator = "#//#")
{
	string stClientRecord = "";

	stClientRecord += client.accountNumber + seperator;
	stClientRecord += client.pinCode + seperator;
	stClientRecord += client.name + seperator;
	stClientRecord += client.phone + seperator;
	stClientRecord += to_string(client.accountBalance);

	return stClientRecord;
}

sClient ReadNewClient()
{
	sClient client;

	cout << "Enter Account Number?: ";
	getline(cin >> ws, client.accountNumber);

	cout << "Enter Pin Code?: ";
	getline(cin, client.pinCode);

	cout << "Enter Name?: ";
	getline(cin, client.name);

	cout << "Enter Phone Number?: ";
	getline(cin, client.phone);

	cout << "Enter Account Balance?: ";
	cin >> (cin, client.accountBalance);

	return client;
}

void addDataLineToFile(string fileName, string stDataLine)
{
	fstream fileRecord;
	fileRecord.open(fileName, ios::out | ios::app);

	if (fileRecord.is_open())
	{
		fileRecord << stDataLine << endl;
		fileRecord.close();
	}
}

void addNewClient()
{
	sClient client;
	client = ReadNewClient();
	addDataLineToFile("Clients_Data_Record.txt", convertRecordToLine(client));
}

void addClients()
{
	char addMore = 'Y';

	do
	{
		cout << "Adding New Client:\n\n";

		addNewClient();
		cout << "\nClient Added Successfully, do you want to add more client?:";
		cin >> addMore;
		cout << endl;

	} while (toupper(addMore) == 'Y');

}

void mainMenuScreen()
{
	cout << "================================================\n";
	cout << "\t\tMain Menu Screen";
	cout << "\n================================================\n";
	cout << "\t    [1] Show Client List.\n";
	cout << "\t    [2] Add New Client.\n";
	cout << "\t    [3] Delete Client.\n";
	cout << "\t    [4] Update Client Info.\n";
	cout << "\t    [5] Find Client.\n";
	cout << "\t    [6] Transaction.\n";
	cout << "\t    [7] Manage Users.\n";
	cout << "\t    [8] Logout.\n";
	cout << "================================================\n";
	cout << "Choose what do you want to do? [1 to 8]? ";
}

void transactionMenuScreen()
{
	cout << "================================================\n";
	cout << "\t\tTransaction Menu Screen";
	cout << "\n================================================\n";
	cout << "\t    [1] Deposit.\n";
	cout << "\t    [2] Withdraw.\n";
	cout << "\t    [3] Total Balances.\n";
	cout << "\t    [4] Main Menu.\n";
	cout << "================================================\n";
	cout << "Choose what do you want to do? [1 to 4]? ";
}

vector<string>vSplit(string text, string delim)
{
	vector<string>vString;

	short pos = 0;
	string sWord;

	while ((pos = text.find(delim)) != std::string::npos)
	{
		sWord = text.substr(0, pos);
		if (sWord != "")
		{
			vString.push_back(sWord);
		}

		text.erase(0, pos + delim.length());
	}

	if (text != "")
	{
		vString.push_back(text);
	}

	return vString;
}

sClient convertLineToRecord(string line, string seperator = "#//#")
{
	sClient client;
	vector<string>vClientData;

	vClientData = vSplit(line, seperator);

	client.accountNumber = vClientData[0];
	client.pinCode = vClientData[1];
	client.name = vClientData[2];
	client.phone = vClientData[3];
	client.accountBalance = stod(vClientData[4]);

	return client;
}

vector <sClient> loadClientsDataFromFile(string fileName)
{

	vector<sClient> vClients;
	fstream fileRecord;
	fileRecord.open(fileName, ios::in); //Read Mode.

	if (fileRecord.is_open())
	{
		string line;
		sClient client;

		while (getline(fileRecord, line))
		{
			client = convertLineToRecord(line);
			vClients.push_back(client);
		}

		fileRecord.close();
	}

	return vClients;
}

void printClientCard(sClient client)
{
	cout << "| " << setw(15) << left << client.accountNumber;
	cout << "| " << setw(10) << left << client.pinCode;
	cout << "| " << setw(40) << left << client.name;
	cout << "| " << setw(12) << left << client.phone;
	cout << "| " << setw(12) << left << client.accountBalance;
}

void printClientsBalances(sClient client)
{
	cout << "| " << setw(15) << left << client.accountNumber;
	cout << "| " << setw(40) << left << client.name;
	cout << "| " << setw(12) << left << client.accountBalance;
}

bool findRecordByAccountNumber(sClient& client, vector<sClient> vClients, string& accountNumber)
{
	for (sClient& c : vClients)
	{
		if (c.accountNumber == accountNumber)
		{
			client = c;
			return true;
		}
	}
	return false;
}

bool findRecordByAccountNumber(sClient& client, string& accountNumber)
{
	vector<sClient>vClients = loadClientsDataFromFile(clientFileName);
	for (sClient& c : vClients)
	{
		if (c.accountNumber == accountNumber)
		{
			client = c;
			return true;
		}
	}
	return false;
}

vector<sClient> saveClientsDataToFile(string fileName, vector<sClient> vClients)
{
	fstream myFile;
	myFile.open(fileName, ios::out); //OverWrite.

	string dataLine;

	if (myFile.is_open())
	{
		for (sClient& c : vClients)
		{
			dataLine = convertRecordToLine(c);
			myFile << dataLine << endl;
		}
		myFile.close();
	}

	return vClients;
}

vector<sClient> saveClientsDataToFileAfterDelete(string fileName, vector<sClient> vClients)
{
	fstream myFile;
	myFile.open(fileName, ios::out); //OverWrite.

	string dataLine;

	if (myFile.is_open())
	{
		for (sClient& c : vClients)
		{
			if (c.markForDelete == false)
			{
				dataLine = convertRecordToLine(c);
				myFile << dataLine << endl;
			}
		}

		myFile.close();
	}

	return vClients;
}

sClient changeClientCard(string accountNumber)
{
	sClient client;

	client.accountNumber = accountNumber;

	cout << "Enter Pin Code? ";
	getline(cin >> ws, client.pinCode);

	cout << "Enter Name? ";
	getline(cin, client.name);

	cout << "Enter Phone Number? ";
	getline(cin, client.phone);

	cout << "Enter Account Balance? ";
	cin >> (cin, client.accountBalance);

	return client;
}

bool markClientForDeleteByAccountNumber(string accountNumber, vector <sClient>& vClients)
{
	for (sClient& c : vClients)
	{
		if (c.accountNumber == accountNumber)
		{
			c.markForDelete = true;
			return true;
		}
	}
	return false;
}

bool deleteClientByAccountNumber(string accountNumber, vector <sClient>& vClients)
{
	sClient client;
	char answer = 'n';

	if (findRecordByAccountNumber(client, vClients, accountNumber))
	{
		printClientCard(client);

		cout << "\n\nAre You Sure You Want To Delete This Client? y/n ? ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y')
		{
			markClientForDeleteByAccountNumber(accountNumber, vClients);
			saveClientsDataToFileAfterDelete(clientFileName, vClients);

			//refresh clients:
			vClients = loadClientsDataFromFile(clientFileName);

			cout << "\n\nClient Deleted Successfully";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << accountNumber << ") is Not Found!";
		return false;
	}
}

bool updateClientByAccountNumber(string accountNumber, vector <sClient>& vClients)
{
	sClient client;
	char answer = 'n';

	if (findRecordByAccountNumber(client, vClients, accountNumber))
	{
		printClientCard(client);

		cout << "\n\nAre You Sure You Want To Update This Client? y/n ? ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y')
		{


			for (sClient& c : vClients)
			{
				if (c.accountNumber == accountNumber)
				{
					c = changeClientCard(accountNumber);
					break;
				}
			}

			saveClientsDataToFile(clientFileName, vClients);

			cout << "\n\nClient Updated Successfully";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << accountNumber << ") is Not Found!";
		return false;
	}
}

bool depositByAccountNumber(string accountNumber, vector <sClient>& vClients)
{
	sClient client;
	char answer = 'n';
	double deposit = 0;

	if (findRecordByAccountNumber(client, vClients, accountNumber))
	{
		printClientCard(client);

		cout << "\n\nAre You Sure You Want To Deposit To This Client? y/n ? ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y')
		{
			for (sClient& c : vClients)
			{
				if (c.accountNumber == accountNumber)
				{
					cout << "\nPlease Enter Deposit Amount? ";
					cin >> deposit;
					c.accountBalance += deposit;
					break;
				}
			}

			saveClientsDataToFile(clientFileName, vClients);

			cout << "\n\nDeposit Done Successfully";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << accountNumber << ") is Not Found!";
		return false;
	}
}

bool withdrawByAccountNumber(string accountNumber, vector <sClient>& vClients)
{
	sClient client;
	char answer = 'n';
	double withdraw = 0;

	if (findRecordByAccountNumber(client, vClients, accountNumber))
	{
		printClientCard(client);

		cout << "\n\nAre You Sure You Want To Withdraw To This Client? y/n ? ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y')
		{
			for (sClient& c : vClients)
			{
				if (c.accountNumber == accountNumber)
				{
					cout << "\nPlease Enter Deposit Amount? ";
					cin >> withdraw;
					if (withdraw > c.accountBalance)
					{
						cout << "Amount Exceeds the Balance, you can withdraw up to: " << c.accountBalance;
						system("pause");
						cout << endl;
						break;
					}
					else
					{
						c.accountBalance -= withdraw;
						break;
					}
				}
			}

			saveClientsDataToFile(clientFileName, vClients);

			cout << "\n\nDeposit Done Successfully";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << accountNumber << ") is Not Found!";
		return false;
	}
}

void printAllClientsData(vector<sClient>vClients)
{
	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Account Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	for (sClient& client : vClients)
	{
		printClientCard(client);
		cout << endl;
	}
}

void printTotalBalances(vector<sClient>vClients)
{

	double totalBalance = 0;

	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Account Number";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	for (sClient& client : vClients)
	{
		totalBalance += client.accountBalance;
		printClientsBalances(client);
		cout << endl;
	}
	cout << "\n\t\t\t\t\tTotal Balance = " << totalBalance;
}

//after this line everything belongs to the user:

struct stUser
{
	string name;
	string password;
	short permission = 0;
	bool markForDelete = false;
};

string enterUsername(string message)
{
	string userName;
	cout << message;
	cin >> userName;
	return userName;
}

short readPermission()
{

	short permission = 0;
	string access = "";

	cout << "Do you want to give full access to? y/n?: ";
	cin >> access;
	if (access == "y")
	{
		return permission = -1;
	}
	else
	{
		cout << "\nDo you want to give access to: \n";

		cout << "Show client list? y/n?: ";
		cin >> access;
		if (access == "y")
		{
			permission += pow(2, 0);
		}

		cout << "Add new client? y/n?: ";
		cin >> access;
		if (access == "y")
		{
			permission += pow(2, 1);
		}

		cout << "Delete Client? y/n?: ";
		cin >> access;
		if (access == "y")
		{
			permission += pow(2, 2);
		}

		cout << "Update Client? y/n?: ";
		cin >> access;
		if (access == "y")
		{
			permission += pow(2, 3);
		}

		cout << "Find Client? y/n?: ";
		cin >> access;
		if (access == "y")
		{
			permission += pow(2, 4);
		}

		cout << "Transaction? y/n?: ";
		cin >> access;
		if (access == "y")
		{
			permission += pow(2, 5);
		}

		cout << "Manage Users? y/n?: ";
		cin >> access;
		if (access == "y")
		{
			permission += pow(2, 6);
		}

		return permission;
	}
}

bool userExistsByUsername(stUser user, string userName);

stUser readNewUser()
{
	stUser user;

	cout << "Enter Username?: ";
	getline(cin >> ws, user.name);

	while (userExistsByUsername(user, user.name))
	{
		cout << "\nUser with username (" << user.name << ") exists. Enter new one:";
		getline(cin >> ws, user.name);
	}

	cout << "Enter Password: ";
	getline(cin, user.password);

	user.permission = readPermission();

	return user;
}

void login();

string convertUserRecordToLine(stUser user, string seperator = "#//#")
{
	string stUserRecord = "";

	stUserRecord += user.name + seperator;
	stUserRecord += user.password + seperator;
	stUserRecord += to_string(user.permission);

	return stUserRecord;
}

void addNewUser()
{
	stUser user;
	user = readNewUser();
	addDataLineToFile("Users.txt", convertUserRecordToLine(user));
}

void addUsers()
{
	char addMore = 'Y';

	do
	{
		cout << "Adding New Users:\n\n";

		addNewUser();
		cout << "\nUser Added Successfully, do you want to add more User?:";
		cin >> addMore;
		cout << endl;

	} while (toupper(addMore) == 'Y');

}

stUser convertUserLineToRecord(string line, string seperator = "#//#")
{
	stUser user;
	vector<string>vUserData;

	vUserData = vSplit(line, seperator);

	user.name = vUserData[0];
	user.password = vUserData[1];
	user.permission = stoi(vUserData[2]);

	return user;
}

vector <stUser> loadUserDataFromFile(string fileName)
{

	vector<stUser> vUsers;
	fstream fileRecord;
	fileRecord.open(fileName, ios::in); //Read Mode.

	if (fileRecord.is_open())
	{
		string line;
		stUser user;

		while (getline(fileRecord, line))
		{
			user = convertUserLineToRecord(line);
			vUsers.push_back(user);
		}

		fileRecord.close();
	}

	return vUsers;
}

void printUserCard(stUser user)
{
	cout << "| " << setw(15) << left << user.name;
	cout << "| " << setw(10) << left << user.password;
	cout << "| " << setw(40) << left << user.permission;
}

void printAllUsersData(vector<stUser>vUsers)
{
	cout << "\n\t\t\t\t\tClient List (" << vUsers.size() << ") User(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Name";
	cout << "| " << left << setw(10) << "Password";
	cout << "| " << left << setw(40) << "Permission";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	for (stUser& user : vUsers)
	{
		printUserCard(user);
		cout << endl;
	}
}

bool findUserByUsername(stUser& user, vector<stUser> vUsers, string& userName)
{
	for (stUser& u : vUsers)
	{
		if (u.name == userName)
		{
			user = u;
			return true;
		}
	}
	return false;
}

bool findUserByUsername(stUser& user, string& userName)
{
	vector<stUser>vUsers = loadUserDataFromFile(userFileName);
	for (stUser& u : vUsers)
	{
		if (u.name == userName)
		{
			user = u;
			return true;
		}
	}
	return false;
}

bool userExistsByUsername(stUser user, string userName)
{
	return findUserByUsername(user, user.name);
}

bool markUserForDeleteByUsername(string Username, vector <stUser>& vUsers)
{
	for (stUser& u : vUsers)
	{
		if (u.name == Username)
		{
			u.markForDelete = true;
			return true;
		}
	}
	return false;
}

vector<stUser> saveUserDataToFileAfterDelete(string fileName, vector<stUser> vUsers)
{
	fstream myFile;
	myFile.open(fileName, ios::out); //OverWrite.

	string dataLine;

	if (myFile.is_open())
	{
		for (stUser& u : vUsers)
		{
			if (u.markForDelete == false)
			{
				dataLine = convertUserRecordToLine(u);
				myFile << dataLine << endl;
			}
		}

		myFile.close();
	}

	return vUsers;
}

vector<stUser> saveUsersDataToFile(string fileName, vector<stUser> vUsers)
{
	fstream myFile;
	myFile.open(fileName, ios::out); //OverWrite.

	string dataLine;

	if (myFile.is_open())
	{
		for (stUser& u : vUsers)
		{
			dataLine = convertUserRecordToLine(u);
			myFile << dataLine << endl;
		}
		myFile.close();
	}

	return vUsers;
}

vector <stUser> loadUsersDataFromFile(string fileName)
{

	vector<stUser> vUsers;
	fstream fileRecord;
	fileRecord.open(fileName, ios::in); //Read Mode.

	if (fileRecord.is_open())
	{
		string line;
		stUser user;

		while (getline(fileRecord, line))
		{
			user = convertUserLineToRecord(line);
			vUsers.push_back(user);
		}

		fileRecord.close();
	}

	return vUsers;
}

stUser changeUserCard(string userName)
{
	stUser user;

	cout << "Enter Username?: ";
	getline(cin >> ws, user.name);

	while (userExistsByUsername(user, user.name))
	{
		cout << "\nUser with username (" << user.name << ") exists. Enter new one:";
		getline(cin >> ws, user.name);
	}

	cout << "Enter Password: ";
	getline(cin, user.password);

	user.permission = readPermission();

	return user;
}

bool updateUserByAccountNumber(string userName, vector <stUser>& vUsers)
{
	stUser user;
	char answer = 'n';

	if (findUserByUsername(user, vUsers, userName))
	{
		printUserCard(user);

		cout << "\n\nAre You Sure You Want To Update This User? y/n ? ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y')
		{


			for (stUser& u : vUsers)
			{
				if (u.name == userName)
				{
					u = changeUserCard(userName);
					break;
				}
			}

			saveUsersDataToFile(userFileName, vUsers);

			cout << "\n\nUser Updated Successfully";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Username (" << userName << ") is Not Found!";
		return false;
	}
}

bool deleteUserByUsername(string userName, vector <stUser>& vUsers)
{
	stUser user;
	char answer = 'n';

	if (findUserByUsername(user, vUsers, userName))
	{
		printUserCard(user);

		cout << "\n\nAre You Sure You Want To Delete This User? y/n ? ";
		cin >> answer;
		if (answer == 'y' || answer == 'Y')
		{
			markUserForDeleteByUsername(userName, vUsers);
			saveUserDataToFileAfterDelete(userFileName, vUsers);

			//refresh clients:
			vUsers = loadUserDataFromFile(userFileName);

			cout << "\n\nClient Deleted Successfully";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << userName << ") is Not Found!";
		return false;
	}
}

void manageUsersMenuScreen()
{
	cout << "================================================\n";
	cout << "\t\tManage Users Menu Screen";
	cout << "\n================================================\n";
	cout << "\t    [1] List Users.\n";
	cout << "\t    [2] Add New User.\n";
	cout << "\t    [3] Delete User.\n";
	cout << "\t    [4] Update User.\n";
	cout << "\t    [5] Find User.\n";
	cout << "\t    [6] Main Menu.\n";
	cout << "================================================\n";
	cout << "Choose what do you want to do? [1 to 6]? ";
}

void recordBankSystem(stUser user)
{

	short optionTwo = 2;

	short permission = user.permission;

	short numberOfOption = 1;

	while (numberOfOption > 0 && numberOfOption < 9)
	{
		system("cls");

		//the menu procedure:
		mainMenuScreen();

		//entering the option function:
		short numberOfOption = MenuScreenOption();

		//if the user enterd [1] it will display all clients info:
		if (numberOfOption == 1 && ((permission & 1) > 0))
		{
			system("cls");
			vector<sClient>vClients = loadClientsDataFromFile(clientFileName);
			printAllClientsData(vClients);

		}
		//if the user enterd [2] it will add new client to the system:
		else if (numberOfOption == 2 && ((permission & 2) > 0))
		{
			if (((permission & 2) == 0))
				cout << "You dont have access";
			system("cls\n");
			cout << "--------------------------------------------------\n";
			cout << "\t\tAdd New Client Screen";
			cout << "\n-------------------------------------------------\n";
			addClients();
		}
		//if the user enterd[3] it will delete client from the system:
		else if (numberOfOption == 3 && ((permission & 4) > 0))
		{
			system("cls\n");
			cout << "--------------------------------------------------\n";
			cout << "\t\tDelete Client Screen";
			cout << "\n-------------------------------------------------\n";
			vector <sClient> vClients = loadClientsDataFromFile(clientFileName);
			string accountNumber = enterAccountNumber("Please Enter Account Number?: ");
			cout << endl;
			deleteClientByAccountNumber(accountNumber, vClients);

		}
		//if the user enterd [4] it will update client to the system: 
		else if (numberOfOption == 4 && ((permission & 8) > 0))
		{
			system("cls\n");
			cout << "--------------------------------------------------\n";
			cout << "\t\tUpdate Client Info Screen";
			cout << "\n-------------------------------------------------\n";
			vector <sClient> vClients = loadClientsDataFromFile(clientFileName);
			string accountNumber = enterAccountNumber("Please Enter Account Number?: ");
			cout << endl;

			updateClientByAccountNumber(accountNumber, vClients);
		}
		//if the user enterd [5] then the user can search for clients:
		else if (numberOfOption == 5 && ((permission & 16) > 0))
		{
			system("cls\n");
			cout << "--------------------------------------------------\n";
			cout << "\t\tFind Client Screen";
			cout << "\n-------------------------------------------------\n";
			sClient client;
			string accountNumber = enterAccountNumber("Please Enter Account Number?: ");
			cout << endl;
			if (findRecordByAccountNumber(client, accountNumber))
				printClientCard(client);
			else
				cout << "\nClient With Account Number (" << accountNumber << ") Not Found.";

		}
		//if the user enterd [6] then the user can use the transaction features:
		else if (numberOfOption == 6 && ((permission & 32) > 0))
		{
			short numberOfOptionT = 1;

			while (numberOfOptionT > 0 && numberOfOptionT < 5)
			{
				system("cls");

				//Transaction menu procedure:
				transactionMenuScreen();

				//Enter the number of option function:
				numberOfOptionT = MenuScreenOption();

				//the user can deposit based on the client account number:
				if (numberOfOptionT == 1)
				{
					system("cls\n");
					cout << "--------------------------------------------------\n";
					cout << "\t\tDeposit Screen";
					cout << "\n-------------------------------------------------\n";
					vector <sClient> vClients = loadClientsDataFromFile(clientFileName);
					string accountNumber = enterAccountNumber("Please Enter Account Number?: ");
					cout << endl;

					depositByAccountNumber(accountNumber, vClients);
				}
				//the user can withdraw based on the client account number:
				else if (numberOfOptionT == 2)
				{
					system("cls\n");
					cout << "--------------------------------------------------\n";
					cout << "\t\tWithdraw Screen";
					cout << "\n-------------------------------------------------\n";
					vector <sClient> vClients = loadClientsDataFromFile(clientFileName);
					string accountNumber = enterAccountNumber("Please Enter Account Number?: ");
					cout << endl;

					withdrawByAccountNumber(accountNumber, vClients);
				}
				//the user can see the total balnace of each client:
				else if (numberOfOptionT == 3)
				{
					system("cls");
					vector<sClient>vClients = loadClientsDataFromFile(clientFileName);
					printTotalBalances(vClients);
					cout << endl;
					system("pause");
				}
				//if the user enterd 4 or any number it will go back to the main menu:
				else
				{
					break;
				}
			}
		}
		//if the user enterd [7] then the user will go the manage users screen:
		else if (numberOfOption == 7 && ((permission & 64) > 0))
		{
			short numberOfOptionM = 1;

			while (numberOfOptionM > 0 && numberOfOptionM < 7)
			{
				system("cls\n");
				//Manage Users menu procedure:
				manageUsersMenuScreen();

				//Enter the number of option function:
				numberOfOptionM = MenuScreenOption();

				if (numberOfOptionM == 1)
				{
					system("cls\n");
					vector<stUser> vUsers = loadUserDataFromFile(userFileName);
					printAllUsersData(vUsers);
					system("pause");
				}
				else if (numberOfOptionM == 2)
				{
					system("cls\n");
					cout << "--------------------------------------------------\n";
					cout << "\t\tAdd New User Screen";
					cout << "\n-------------------------------------------------\n";
					addUsers();
				}
				else if (numberOfOptionM == 3)
				{
					system("cls\n");
					cout << "--------------------------------------------------\n";
					cout << "\t\tDelete User Screen";
					cout << "\n-------------------------------------------------\n";
					vector <stUser> vUsers = loadUserDataFromFile(userFileName);
					string userName = enterUsername("Please Enter Username?: ");

					if (userName == "Admin")
					{
						cout << "\n\nYou Cannot Delete This User.\n\n";
						break;
						system("pause");
					}

					cout << endl;
					deleteUserByUsername(userName, vUsers);
				}
				else if (numberOfOptionM == 4)
				{
					system("cls\n");
					cout << "--------------------------------------------------\n";
					cout << "\t\tUpdate User Info Screen";
					cout << "\n-------------------------------------------------\n";
					vector <stUser> vUsers = loadUserDataFromFile(userFileName);
					string userName = enterUsername("Please Enter A Username?: ");
					cout << endl;

					updateUserByAccountNumber(userName, vUsers);
				}
				else if (numberOfOptionM == 5)
				{
					system("cls\n");
					cout << "--------------------------------------------------\n";
					cout << "\t\tFind User Screen";
					cout << "\n-------------------------------------------------\n";
					stUser user;
					string userName = enterUsername("Please Enter Username?: ");
					cout << endl;
					if (findUserByUsername(user, userName))
						printUserCard(user);
					else
						cout << "\nUser with Username (" << userName << ") Not Found.";
					system("pause");
				}
				else
				{
					break;
				}

			}
		}
		//if the user enterd [8] then the user will logout from the system:
		else if (numberOfOption == 8)
		{
			system("cls\n");
			login();
		}

		int requiredPermission = 1 << (numberOfOption - 1);

		if ((permission & requiredPermission) == 0)
		{
			system("cls");
			cout << "----------------------------------\n";
			cout << "Access Denied\n";
			cout << "You don't have permission\n";
			cout << "Contact admin\n";
			cout << "----------------------------------\n";
		}
		//if the user enterd any button it will go back to the main menu:
		cout << endl;
		system("pause");
	}
}

void login()
{
	string userName = "";
	string userPassword = "";
	bool status = false;

	vector <stUser> vUsers = loadUserDataFromFile(userFileName);

	cout << "--------------------------------------------------\n";
	cout << "\t\tLogin Screen";
	cout << "\n-------------------------------------------------\n";

	while (true)
	{
		cout << "Enter Username: ";
		cin >> userName;

		cout << "Enter Password: ";
		cin >> userPassword;

		for (stUser user : vUsers)
		{
			if (userName == user.name && userPassword == user.password)
			{
				recordBankSystem(user);
			}
		}

		if (status == false)
		{
			system("cls\n");
			cout << "--------------------------------------------------\n";
			cout << "\t\tLogin Screen";
			cout << "\n-------------------------------------------------\n";
			cout << "Ivalid Username/Password!\n";
		}

	}
}

int main()
{
	login();

	return 0;
}