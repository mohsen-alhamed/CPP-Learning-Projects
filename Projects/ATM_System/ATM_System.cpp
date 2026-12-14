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
	cout << "\t    [7] Exit.\n";
	cout << "================================================\n";
	cout << "Choose what do you want to do? [1 to 7]? ";
}

void ATM_menuScreen()
{
	cout << "================================================\n";
	cout << "\t\tATM Main Menu Screen";
	cout << "\n================================================\n";
	cout << "\t    [1] Quick withdraw.\n";
	cout << "\t    [2] Normal Withdraw.\n";
	cout << "\t    [3] Deposit.\n";
	cout << "\t    [4] Check balance.\n";
	cout << "\t    [5] Logout.\n";
	cout << "================================================\n";
	cout << "Choose what do you want to do? [1 to 5]? ";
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
	short choose = 0;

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
					cout << "\t\t[1] 20 \t\t [2] 50\n";
					cout << "\t\t[3] 100 \t\t [4] 200\n";
					cout << "\t\t[5] 400 \t\t [6] 600\n";
					cout << "\t\t[7] 800 \t\t [8] 1000\n";
					cout << "\t\t[9] Exit\n\n";

					cout << "Your balance = " << c.accountBalance;
					cout << "\nChoose what to withdraw from [1] to [8]?: ";
					cin >> choose;
					if (choose == 1)
					{
						withdraw = 20;
					}
					else if (choose == 2)
					{
						withdraw = 50;
					}
					else if (choose == 3)
					{
						withdraw = 100;
					}
					else if (choose == 4)
					{
						withdraw = 200;
					}
					else if (choose == 5)
					{
						withdraw = 400;
					}
					else if (choose == 6)
					{
						withdraw = 600;
					}
					else if (choose == 7)
					{
						withdraw = 800;
					}
					else if (choose == 8)
					{
						withdraw = 100;
					}
					else
					{
						break;
					}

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

bool normalWithdrawByAccountNumber(string accountNumber, vector <sClient>& vClients)
{
	sClient client;
	char answer = 'n';
	int withdraw = 0;
	short choose = 0;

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

					while (true)
					{
						cout << "Please enter the amount you want to withdraw and must be divisible by 5 :";
						cin >> withdraw;

						if (withdraw % 5 == 0)
						{
							break;
						}
						else
						{
							system("cls");
						}
					}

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

void printTotalBalances(vector<sClient>vClients, string accountNumber)
{

	double totalBalance = 0;

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Account Number";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	for (sClient& client : vClients)
	{
		if (accountNumber == client.accountNumber)
		{
			totalBalance += client.accountBalance;
			printClientsBalances(client);
			cout << endl;
			break;
		}
	}
	cout << "\n\t\t\t\t\tBalance = " << totalBalance;
}

void login();

void ATM_System(string accountNumber)
{
	short numberOfOptionT = 1;

	while (numberOfOptionT > 0 && numberOfOptionT < 5)
	{
		system("cls");

		//ATM menu procedure:
		ATM_menuScreen();

		//Enter the number of option function:
		numberOfOptionT = MenuScreenOption();

		if (numberOfOptionT == 1)
		{
			system("cls\n");
			cout << "--------------------------------------------------\n";
			cout << "\t\tQuick Withdraw Screen";
			cout << "\n-------------------------------------------------\n";
			vector <sClient> vClients = loadClientsDataFromFile(clientFileName);
			cout << endl;

			withdrawByAccountNumber(accountNumber, vClients);
		}
		else if (numberOfOptionT == 2)
		{
			system("cls\n");
			cout << "--------------------------------------------------\n";
			cout << "\t\tWithdraw Screen";
			cout << "\n-------------------------------------------------\n";
			vector <sClient> vClients = loadClientsDataFromFile(clientFileName);
			cout << endl;

			normalWithdrawByAccountNumber(accountNumber, vClients);
		}
		else if (numberOfOptionT == 3)
		{
			system("cls\n");
			cout << "--------------------------------------------------\n";
			cout << "\t\tDeposit Screen";
			cout << "\n-------------------------------------------------\n";
			vector <sClient> vClients = loadClientsDataFromFile(clientFileName);
			cout << endl;

			depositByAccountNumber(accountNumber, vClients);
		}
		else if (numberOfOptionT == 4)
		{
			system("cls");
			vector<sClient>vClients = loadClientsDataFromFile(clientFileName);
			printTotalBalances(vClients, accountNumber);
			cout << endl;
			system("pause");
		}
		else if (numberOfOptionT == 5)
		{
			system("cls");
			login();
		}
		else
		{
			system("pause");
			break;
		}
	}
}

void login()
{
	string accountNumber = "";
	string pinCode = "";
	bool status = false;

	vector <sClient> vClients = loadClientsDataFromFile(clientFileName);

	cout << "--------------------------------------------------\n";
	cout << "\t\tLogin Screen";
	cout << "\n-------------------------------------------------\n";

	while (true)
	{
		cout << "Enter Account Number: ";
		cin >> accountNumber;

		cout << "Enter Pin Code: ";
		cin >> pinCode;

		for (sClient client : vClients)
		{
			if (accountNumber == client.accountNumber && pinCode == client.pinCode)
			{
				status = true;
				system("cls\n");
				ATM_System(accountNumber);
			}
		}

		if (status == false)
		{
			system("cls\n");
			cout << "--------------------------------------------------\n";
			cout << "\t\tLogin Screen";
			cout << "\n-------------------------------------------------\n";
			cout << "Ivalid Account Number/Pin code!\n";
		}

	}
}

int main()
{
	login();

	return 0;
}