#include <iostream>
#include <cstdlib>
#include <time.h>
#include <cmath>
#include <string>
#include <stdlib.h>  
using namespace std;
//strcture where that will be used to display final results:
struct stMathResults {
	short numberOfQuestions;
	string questionLevel;
	string operationType;
	short numberOfRightAnswers;
	short numberOfWrongAnswers;
};
//function used to produce random math problems:
int randomNumber(int from, int to) // 1 ... 3
{
	int ranNum = rand() % (to - from + 1) + from;
	return ranNum;
}
//function to ask the user how many questions he want to answer:
short readHowManyRounds(string message)
{
	short round = 0;

	do
	{
		cout << message;
		cin >> round;
	} while (round > 10 || round <= 0);

	return round;
}
//function to ask the user to choose the level of the difficulty:
short operationLevel(string message)
{
	short level = 0;
	do
	{
		cout << message;
		cin >> level;
	} while (level > 4 || level <= 0);
	return level;
}
//function to ask the user to choose the type of operations: 
short operationType(string message)
{
	short type = 0;
	do
	{
		cout << message;
		cin >> type;
	} while (type > 5 || type <= 0);
	return type;
}
//procedure to start the math operation and display the final results in the end:
void startMath(short round, short level, short type, stMathResults mathResults)
{
	int firstNumber;
	int secondNumber;
	int answer;
	short numberOfRightAnswers = 0;
	short numberOfWorngAnswers = 0;
	short count = 1;
	while (count <= round)
	{
		cout << "\nQuestuon [" << count << "/" << round << "]\n\n";
		//SUM:
		if (level == 1 && type == 1)
		{
			firstNumber = randomNumber(1, 20);
			secondNumber = randomNumber(1, 20);
			cout << firstNumber << endl;
			cout << secondNumber;
			cout << "\n__________(+)\n";
			cin >> answer;
			if (answer == firstNumber + secondNumber)
			{
				numberOfRightAnswers++;
				system("color 2e");
				cout << "Right Answer (:\n\n";
			}
			else
			{
				numberOfWorngAnswers++;
				cout << "\a";
				system("color 4e");
				cout << "Wrong Answer ):\n\n";
			}
		}
		else if (level == 2 && type == 1)
		{
			firstNumber = randomNumber(20, 40);
			secondNumber = randomNumber(20, 40);
			cout << firstNumber << endl;
			cout << secondNumber;
			cout << "\n__________(+)\n";
			cin >> answer;
			if (answer == firstNumber + secondNumber)
			{
				numberOfRightAnswers++;
				system("color 2e");
				cout << "Right Answer (:\n\n";
			}
			else
			{
				numberOfWorngAnswers++;
				cout << "\a";
				system("color 4e");
				cout << "Wrong Answer ):\n\n";
			}
		}
		else if (level == 3 && type == 1)
		{
			firstNumber = randomNumber(40, 100);
			secondNumber = randomNumber(40, 100);
			cout << firstNumber << endl;
			cout << secondNumber;
			cout << "\n__________(+)\n";
			cin >> answer;
			if (answer == firstNumber + secondNumber)
			{
				numberOfRightAnswers++;
				system("color 2e");
				cout << "Right Answer (:\n\n";
			}
			else
			{
				numberOfWorngAnswers++;
				cout << "\a";
				system("color 4e");
				cout << "Wrong Answer ):\n\n";
			}
		}
		else if (level == 4 && type == 1)
		{
			firstNumber = randomNumber(1, 100);
			secondNumber = randomNumber(1, 100);
			cout << firstNumber << endl;
			cout << secondNumber;
			cout << "\n__________(+)\n";
			cin >> answer;
			if (answer == firstNumber + secondNumber)
			{
				numberOfRightAnswers++;
				system("color 2e");
				cout << "Right Answer (:\n\n";
			}
			else
			{
				numberOfWorngAnswers++;
				cout << "\a";
				system("color 4e");
				cout << "Wrong Answer ):\n\n";
			}
		}
		//SUB:
		if (level == 1 && type == 2)
		{
			firstNumber = randomNumber(1, 20);
			secondNumber = randomNumber(1, 20);
			cout << firstNumber << endl;
			cout << secondNumber;
			cout << "\n__________(-)\n";
			cin >> answer;
			if (answer == firstNumber - secondNumber)
			{
				numberOfRightAnswers++;
				system("color 2e");
				cout << "Right Answer (:\n\n";
			}
			else
			{
				numberOfWorngAnswers++;
				cout << "\a";
				system("color 4e");
				cout << "Wrong Answer ):\n\n";
			}
		}
		else if (level == 2 && type == 2)
		{
			firstNumber = randomNumber(20, 40);
			secondNumber = randomNumber(20, 40);
			cout << firstNumber << endl;
			cout << secondNumber;
			cout << "\n__________(-)\n";
			cin >> answer;
			if (answer == firstNumber - secondNumber)
			{
				numberOfRightAnswers++;
				system("color 2e");
				cout << "Right Answer (:\n\n";
			}
			else
			{
				numberOfWorngAnswers++;
				cout << "\a";
				system("color 4e");
				cout << "Wrong Answer ):\n\n";
			}
		}
		else if (level == 3 && type == 2)
		{
			firstNumber = randomNumber(40, 100);
			secondNumber = randomNumber(40, 100);
			cout << firstNumber << endl;
			cout << secondNumber;
			cout << "\n__________(-)\n";
			cin >> answer;
			if (answer == firstNumber - secondNumber)
			{
				numberOfRightAnswers++;
				system("color 2e");
				cout << "Right Answer (:\n\n";
			}
			else
			{
				numberOfWorngAnswers++;
				cout << "\a";
				system("color 4e");
				cout << "Wrong Answer ):\n\n";
			}
		}
		else if (level == 4 && type == 2)
		{
			firstNumber = randomNumber(1, 100);
			secondNumber = randomNumber(1, 100);
			cout << firstNumber << endl;
			cout << secondNumber;
			cout << "\n__________(-)\n";
			cin >> answer;
			if (answer == firstNumber - secondNumber)
			{
				numberOfRightAnswers++;
				system("color 2e");
				cout << "Right Answer (:\n\n";
			}
			else
			{
				numberOfWorngAnswers++;
				cout << "\a";
				system("color 4e");
				cout << "Wrong Answer ):\n\n";
			}
		}
		//MULTI:
		if (level == 1 && type == 3)
		{
			firstNumber = randomNumber(1, 20);
			secondNumber = randomNumber(1, 20);
			cout << firstNumber << endl;
			cout << secondNumber;
			cout << "\n__________(*)\n";
			cin >> answer;
			if (answer == firstNumber * secondNumber)
			{
				numberOfRightAnswers++;
				system("color 2e");
				cout << "Right Answer (:\n\n";
			}
			else
			{
				numberOfWorngAnswers++;
				cout << "\a";
				system("color 4e");
				cout << "Wrong Answer ):\n\n";
			}
		}
		else if (level == 2 && type == 3)
		{
			firstNumber = randomNumber(20, 40);
			secondNumber = randomNumber(20, 40);
			cout << firstNumber << endl;
			cout << secondNumber;
			cout << "\n__________(*)\n";
			cin >> answer;
			if (answer == firstNumber * secondNumber)
			{
				numberOfRightAnswers++;
				system("color 2e");
				cout << "Right Answer (:\n\n";
			}
			else
			{
				numberOfWorngAnswers++;
				cout << "\a";
				system("color 4e");
				cout << "Wrong Answer ):\n\n";
			}
		}
		else if (level == 3 && type == 3)
		{
			firstNumber = randomNumber(40, 100);
			secondNumber = randomNumber(40, 100);
			cout << firstNumber << endl;
			cout << secondNumber;
			cout << "\n__________(*)\n";
			cin >> answer;
			if (answer == firstNumber * secondNumber)
			{
				numberOfRightAnswers++;
				system("color 2e");
				cout << "Right Answer (:\n\n";
			}
			else
			{
				numberOfWorngAnswers++;
				cout << "\a";
				system("color 4e");
				cout << "Wrong Answer ):\n\n";
			}
		}
		else if (level == 4 && type == 3)
		{
			firstNumber = randomNumber(1, 100);
			secondNumber = randomNumber(1, 100);
			cout << firstNumber << endl;
			cout << secondNumber;
			cout << "\n__________(*)\n";
			cin >> answer;
			if (answer == firstNumber * secondNumber)
			{
				numberOfRightAnswers++;
				system("color 2e");
				cout << "Right Answer (:\n\n";
			}
			else
			{
				numberOfWorngAnswers++;
				cout << "\a";
				system("color 4e");
				cout << "Wrong Answer ):\n\n";
			}
		}
		//DIV:
		if (level == 1 && type == 4)
		{
			firstNumber = randomNumber(1, 20);
			secondNumber = randomNumber(1, 20);
			cout << firstNumber << endl;
			cout << secondNumber;
			cout << "\n__________(/)\n";
			cin >> answer;
			if (answer == firstNumber / secondNumber)
			{
				numberOfRightAnswers++;
				system("color 2e");
				cout << "Right Answer (:\n\n";
			}
			else
			{
				numberOfWorngAnswers++;
				cout << "\a";
				system("color 4e");
				cout << "Wrong Answer ):\n\n";
			}
		}
		else if (level == 2 && type == 4)
		{
			firstNumber = randomNumber(20, 40);
			secondNumber = randomNumber(20, 40);
			cout << firstNumber << endl;
			cout << secondNumber;
			cout << "\n__________(/)\n";
			cin >> answer;
			if (answer == firstNumber / secondNumber)
			{
				numberOfRightAnswers++;
				system("color 2e");
				cout << "Right Answer (:\n\n";
			}
			else
			{
				numberOfWorngAnswers++;
				cout << "\a";
				system("color 4e");
				cout << "Wrong Answer ):\n\n";
			}
		}
		else if (level == 3 && type == 4)
		{
			firstNumber = randomNumber(40, 100);
			secondNumber = randomNumber(40, 100);
			cout << firstNumber << endl;
			cout << secondNumber;
			cout << "\n__________(/)\n";
			cin >> answer;
			if (answer == firstNumber / secondNumber)
			{
				numberOfRightAnswers++;
				system("color 2e");
				cout << "Right Answer (:\n\n";
			}
			else
			{
				numberOfWorngAnswers++;
				cout << "\a";
				system("color 4e");
				cout << "Wrong Answer ):\n\n";
			}
		}
		else if (level == 4 && type == 4)
		{
			firstNumber = randomNumber(1, 100);
			secondNumber = randomNumber(1, 100);
			cout << firstNumber << endl;
			cout << secondNumber;
			cout << "\n__________(/)\n";
			cin >> answer;
			if (answer == firstNumber / secondNumber)
			{
				numberOfRightAnswers++;
				system("color 2e");
				cout << "Right Answer (:\n\n";
			}
			else
			{
				numberOfWorngAnswers++;
				cout << "\a";
				system("color 4e");
				cout << "Wrong Answer ):\n\n";
			}
		}
		//MIX:
		//Lv1:
		char mixOperation = randomNumber(1, 4);
		if (level == 1 && type == 5)
		{
			firstNumber = randomNumber(1, 20);
			secondNumber = randomNumber(1, 20);
			cout << firstNumber << endl;
			cout << secondNumber;
			if (mixOperation == 1)
			{
				cout << "\n__________(+)\n";
			}
			else if (mixOperation == 2)
			{
				cout << "\n__________(-)\n";
			}
			else if (mixOperation == 3)
			{
				cout << "\n__________(*)\n";
			}
			else
			{
				cout << "\n__________(/)\n";
			}
			cin >> answer;
			if (mixOperation == 1)
			{
				if (answer == firstNumber + secondNumber)
				{
					numberOfRightAnswers++;
					system("color 2e");
					cout << "Right Answer (:\n\n";
				}
				else
				{
					numberOfWorngAnswers++;
					cout << "\a";
					system("color 4e");
					cout << "Wrong Answer ):\n\n";
				}
			}
			else if (mixOperation == 2)
			{
				if (answer == firstNumber - secondNumber)
				{
					numberOfRightAnswers++;
					system("color 2e");
					cout << "Right Answer (:\n\n";
				}
				else
				{
					numberOfWorngAnswers++;
					cout << "\a";
					system("color 4e");
					cout << "Wrong Answer ):\n\n";
				}
			}
			else if (mixOperation == 3)
			{
				if (answer == firstNumber * secondNumber)
				{
					numberOfRightAnswers++;
					system("color 2e");
					cout << "Right Answer (:\n\n";
				}
				else
				{
					numberOfWorngAnswers++;
					cout << "\a";
					system("color 4e");
					cout << "Wrong Answer ):\n\n";
				}
			}
			else if (mixOperation == 4)
			{
				if (answer == firstNumber / secondNumber)
				{
					numberOfRightAnswers++;
					system("color 2e");
					cout << "Right Answer (:\n\n";
				}
				else
				{
					numberOfWorngAnswers++;
					cout << "\a";
					system("color 4e");
					cout << "Wrong Answer ):\n\n";
				}
			}
		}
		//Lv2:
		if (level == 2 && type == 5)
		{
			firstNumber = randomNumber(20, 40);
			secondNumber = randomNumber(20, 40);
			cout << firstNumber << endl;
			cout << secondNumber;
			if (mixOperation == 1)
			{
				cout << "\n__________(+)\n";
			}
			else if (mixOperation == 2)
			{
				cout << "\n__________(-)\n";
			}
			else if (mixOperation == 3)
			{
				cout << "\n__________(*)\n";
			}
			else
			{
				cout << "\n__________(/)\n";
			}
			cin >> answer;
			if (mixOperation == 1)
			{
				if (answer == firstNumber + secondNumber)
				{
					numberOfRightAnswers++;
					system("color 2e");
					cout << "Right Answer (:\n\n";
				}
				else
				{
					numberOfWorngAnswers++;
					cout << "\a";
					system("color 4e");
					cout << "Wrong Answer ):\n\n";
				}
			}
			else if (mixOperation == 2)
			{
				if (answer == firstNumber - secondNumber)
				{
					numberOfRightAnswers++;
					system("color 2e");
					cout << "Right Answer (:\n\n";
				}
				else
				{
					numberOfWorngAnswers++;
					cout << "\a";
					system("color 4e");
					cout << "Wrong Answer ):\n\n";
				}
			}
			else if (mixOperation == 3)
			{
				if (answer == firstNumber * secondNumber)
				{
					numberOfRightAnswers++;
					system("color 2e");
					cout << "Right Answer (:\n\n";
				}
				else
				{
					numberOfWorngAnswers++;
					cout << "\a";
					system("color 4e");
					cout << "Wrong Answer ):\n\n";
				}
			}
			else if (mixOperation == 4)
			{
				if (answer == firstNumber / secondNumber)
				{
					numberOfRightAnswers++;
					system("color 2e");
					cout << "Right Answer (:\n\n";
				}
				else
				{
					numberOfWorngAnswers++;
					cout << "\a";
					system("color 4e");
					cout << "Wrong Answer ):\n\n";
				}
			}
		}
		//Lv3:
		if (level == 3 && type == 5)
		{
			firstNumber = randomNumber(40, 100);
			secondNumber = randomNumber(40, 100);
			cout << firstNumber << endl;
			cout << secondNumber;
			if (mixOperation == 1)
			{
				cout << "\n__________(+)\n";
			}
			else if (mixOperation == 2)
			{
				cout << "\n__________(-)\n";
			}
			else if (mixOperation == 3)
			{
				cout << "\n__________(*)\n";
			}
			else
			{
				cout << "\n__________(/)\n";
			}
			cin >> answer;
			if (mixOperation == 1)
			{
				if (answer == firstNumber + secondNumber)
				{
					numberOfRightAnswers++;
					system("color 2e");
					cout << "Right Answer (:\n\n";
				}
				else
				{
					numberOfWorngAnswers++;
					cout << "\a";
					system("color 4e");
					cout << "Wrong Answer ):\n\n";
				}
			}
			else if (mixOperation == 2)
			{
				if (answer == firstNumber - secondNumber)
				{
					numberOfRightAnswers++;
					system("color 2e");
					cout << "Right Answer (:\n\n";
				}
				else
				{
					numberOfWorngAnswers++;
					cout << "\a";
					system("color 4e");
					cout << "Wrong Answer ):\n\n";
				}
			}
			else if (mixOperation == 3)
			{
				if (answer == firstNumber * secondNumber)
				{
					numberOfRightAnswers++;
					system("color 2e");
					cout << "Right Answer (:\n\n";
				}
				else
				{
					numberOfWorngAnswers++;
					cout << "\a";
					system("color 4e");
					cout << "Wrong Answer ):\n\n";
				}
			}
			else if (mixOperation == 4)
			{
				if (answer == firstNumber / secondNumber)
				{
					numberOfRightAnswers++;
					system("color 2e");
					cout << "Right Answer (:\n\n";
				}
				else
				{
					numberOfWorngAnswers++;
					cout << "\a";
					system("color 4e");
					cout << "Wrong Answer ):\n\n";
				}
			}
		}
		//Lv4:
		if (level == 4 && type == 5)
		{
			firstNumber = randomNumber(1, 100);
			secondNumber = randomNumber(1, 100);
			cout << firstNumber << endl;
			cout << secondNumber;
			if (mixOperation == 1)
			{
				cout << "\n__________(+)\n";
			}
			else if (mixOperation == 2)
			{
				cout << "\n__________(-)\n";
			}
			else if (mixOperation == 3)
			{
				cout << "\n__________(*)\n";
			}
			else
			{
				cout << "\n__________(/)\n";
			}
			cin >> answer;
			if (mixOperation == 1)
			{
				if (answer == firstNumber + secondNumber)
				{
					numberOfRightAnswers++;
					system("color 2e");
					cout << "Right Answer (:\n\n";
				}
				else
				{
					numberOfWorngAnswers++;
					cout << "\a";
					system("color 4e");
					cout << "Wrong Answer ):\n\n";
				}
			}
			else if (mixOperation == 2)
			{
				if (answer == firstNumber - secondNumber)
				{
					numberOfRightAnswers++;
					system("color 2e");
					cout << "Right Answer (:\n\n";
				}
				else
				{
					numberOfWorngAnswers++;
					cout << "\a";
					system("color 4e");
					cout << "Wrong Answer ):\n\n";
				}
			}
			else if (mixOperation == 3)
			{
				if (answer == firstNumber * secondNumber)
				{
					numberOfRightAnswers++;
					system("color 2e");
					cout << "Right Answer (:\n\n";
				}
				else
				{
					numberOfWorngAnswers++;
					cout << "\a";
					system("color 4e");
					cout << "Wrong Answer ):\n\n";
				}
			}
			else if (mixOperation == 4)
			{
				if (answer == firstNumber / secondNumber)
				{
					numberOfRightAnswers++;
					system("color 2e");
					cout << "Right Answer (:\n\n";
				}
				else
				{
					numberOfWorngAnswers++;
					cout << "\a";
					system("color 4e");
					cout << "Wrong Answer ):\n\n";
				}
			}
		}
		count++;
	}
	//the final results:
	mathResults.numberOfQuestions = count - 1;
	//
	if (level == 1)
	{
		mathResults.questionLevel = "EASY";
	}
	else if (level == 2)
	{
		mathResults.questionLevel = "MED";
	}
	else if (level == 3)
	{
		mathResults.questionLevel = "HARD";
	}
	else if (level == 4)
	{
		mathResults.questionLevel = "MIX";
	}
	//
	if (type == 1)
	{
		mathResults.operationType = "SUM";
	}
	else if (type == 2)
	{
		mathResults.operationType = "SUB";
	}
	else if (type == 3)
	{
		mathResults.operationType = "MULTI";
	}
	else if (type == 4)
	{
		mathResults.operationType = "DIV";
	}
	else if (type == 5)
	{
		mathResults.operationType = "MIX";
	}
	mathResults.numberOfRightAnswers = numberOfRightAnswers;
	mathResults.numberOfWrongAnswers = numberOfWorngAnswers;
	cout << "__________________________________________________________________\n\n";
	if (numberOfRightAnswers >= numberOfWorngAnswers)
	{
		cout << "\t\t  Final Result is PASSED (:";
	}
	else
	{
		cout << "\t\t  Final Result is FAILED ):";
	}
	cout << "\n__________________________________________________________________\n\n";
	cout << "__________________________[GAME RESULT]___________________________\n";
	cout << " Number of Questions    : " << mathResults.numberOfQuestions << endl;
	cout << " Type of Operation      : " << mathResults.operationType << endl;
	cout << " Question Level         : " << mathResults.questionLevel << endl;
	cout << " Number of Right Answers: " << mathResults.numberOfRightAnswers << endl;
	cout << " Number of Wrong Answers: " << mathResults.numberOfWrongAnswers << endl;
	cout << "__________________________________________________________________";
	cout << endl;
}

int main()
{
	stMathResults mathResults;
	startMath(readHowManyRounds("How Many Question do you want to answer?: "), operationLevel("Enter Question Level [1]:Easy, [2]:Med, [3]:Hard, [4]:Mix ?: "), operationType("Enter Operation Type [1]:Sum, [2]:Sub, [3]:Mul, [4]:Div, [5]:Mix ?: "), mathResults);
	string retry;
	while (true)
	{
		cout << "Do you want to play again? Y/N: ";
		cin >> retry;
		if (retry == "y" || retry == "Y")
		{
			system("color 0e");
			startMath(readHowManyRounds("How Many Question do you want to answer?: "), operationLevel("Enter Question Level [1]:Easy, [2]:Med, [3]:Hard, [4]:Mix ?: "), operationType("Enter Operation Type [1]:Sum, [2]:Sub, [3]:Mul, [4]:Div, [5]:Mix ?: "), mathResults);
		}
		else if (retry == "n" || retry == "N")
		{
			cout << "OK!";
			break;
		}
		else
		{
			cout << "ERROR!!!";
			break;
		}
	}
}