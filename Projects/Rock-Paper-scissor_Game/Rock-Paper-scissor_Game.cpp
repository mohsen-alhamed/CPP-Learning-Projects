#include <iostream>
#include <cstdlib>
#include <time.h>
#include <cmath>
#include <string>
#include <cstdlib> 
using namespace std;

//strcture where that will be used in the final results:
struct stGameResults {

	short gameRounds;
	short playerWonTimes;
	short computerWonTimes;
	short drawTimes;
	string finalWinner;
};

//function used to produce random choices for the computer:
int randomNumber(int from, int to) // 1 ... 3
{
	int ranNum = rand() % (to - from + 1) + from;
	return ranNum;
}

//function to ask the player how many round he wants to play:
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

//procdeure to start the game: -----> choose between(stone, paper, scisssor), display result for each round and final game results.
void startGame(short limit, stGameResults gameResults)
{
	short count = 1;
	short playerChoice;
	short playerWonTimes = 0;
	short computerChoice;
	short computerWonTimes = 0;
	short drawTimes = 0;
	short finalWinner;

	while (count <= limit)
	{
		cout << "\nROUND [" << count << "] Begins:\n\n";
		cout << "Your Choice: [1]:Stone, [2]:Paper, [3]:Sicssors?:";
		cin >> playerChoice;
		computerChoice = randomNumber(1, 3);
		cout << "\n\n__________ROUND[" << count << "]__________\n\n";
		cout << "Player1  Choice: " << playerChoice << endl;
		cout << "Computer Choice: " << computerChoice << endl;
		//if player wins:
		if (playerChoice == 1 && computerChoice == 3)
		{
			system("color 2e");
			cout << "Round Winner   : [Player win]";
			playerWonTimes++;
		}
		else if (playerChoice == 2 && computerChoice == 1)
		{
			system("color 2e");
			cout << "Round Winner   : [Player win]";
			playerWonTimes++;
		}
		else if (playerChoice == 3 && computerChoice == 2)
		{
			system("color 2e");
			cout << "Round Winner   : [Player win]";
			playerWonTimes++;
		}

		//if computer wins:
		else if (computerChoice == 1 && playerChoice == 3)
		{
			cout << "\a";
			system("color 4e");
			cout << "Round Winner   : [Computer win]";
			computerWonTimes++;

		}
		else if (computerChoice == 2 && playerChoice == 1)
		{
			cout << "\a";
			system("color 4e");
			cout << "Round Winner   : [Computer win]";
			computerWonTimes++;
		}
		else if (computerChoice == 3 && playerChoice == 2)
		{
			cout << "\a";
			system("color 4e");
			cout << "Round Winner   : [Computer win]";
			computerWonTimes++;
		}

		//if draw:
		else if (computerChoice == 1 && playerChoice == 1)
		{
			system("color 6e");
			cout << "Round Winner   : [Draw]";
			drawTimes++;
		}
		else if (computerChoice == 2 && playerChoice == 2)
		{
			system("color 6e");
			cout << "Round Winner   : [Draw]";
			drawTimes++;
		}
		else if (computerChoice == 3 && playerChoice == 3)
		{
			system("color 6e");
			cout << "Round Winner   : [Draw]";
			drawTimes++;
		}
		cout << "\n____________________________\n\n";
		count++;
	}

	cout << endl;

	//the final results:
	gameResults.gameRounds = count - 1;
	gameResults.playerWonTimes = playerWonTimes;
	gameResults.computerWonTimes = computerWonTimes;
	gameResults.drawTimes = drawTimes;
	if (playerWonTimes > computerWonTimes)
	{
		gameResults.finalWinner = "Player";
	}
	else if (playerWonTimes < computerWonTimes)
	{
		gameResults.finalWinner = "Computer";
	}
	else
	{
		gameResults.finalWinner = "No Winner";
	}

	cout << "__________________________________________________________________\n\n";
	cout << "\t\t     +++ G A M E  O V E R +++";
	cout << "\n__________________________________________________________________\n\n";
	cout << "__________________________[GAME RESULT]___________________________\n";
	cout << " Game Rounds       :" << gameResults.gameRounds << endl;
	cout << " Player Won Times  :" << gameResults.playerWonTimes << endl;
	cout << " Computer Won Times:" << gameResults.computerWonTimes << endl;
	cout << " Draw Times        :" << gameResults.drawTimes << endl;
	cout << " Final Winner      :" << gameResults.finalWinner << endl;
	cout << "__________________________________________________________________";
	cout << endl;
}

int main()
{
	stGameResults gameResults;
	startGame(readHowManyRounds("how many rounds from 1 to 10 you want to play?: "), gameResults);
	string retry;
	while (true)
	{
		cout << "Do you want to play again? Y/N: ";
		cin >> retry;
		if (retry == "y" || retry == "Y")
		{
			system("color 0e");
			startGame(readHowManyRounds("how many rounds from 1 to 10 you want to play?: "), gameResults);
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