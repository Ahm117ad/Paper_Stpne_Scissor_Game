#include<iostream>
#include<string>
#include<cstdlib>
#include<ctime>
#include<array>

using namespace std;

enum enGameChoice { Paper = 1, Stone = 2, Scissor = 3 };
enum enWinner { Player = 1, Computer = 2, Draw = 3 };

int ReadPsitvieNumber(string messege)
{
	int number;
	do
	{
		cout << messege << endl;
		cin >> number;
	} while (number <= 0);
	return number;
}
int RandomNumber(int From, int To)
{
	int randNumber = rand() % (To - From + 1) + From;
	return randNumber;
}
int ReadNumber()
{
	int number;
	do
	{
		cout << "How many rounds 1 to 10?\n";
		cin >> number;
	} while (number < 1 || number>10);

	return number;
}
//
struct stRoundInfo
{
	short RoundNumber = 0;
	enGameChoice  PlayerChoice;
	enGameChoice ComputerChoice;
	enWinner Winner;
	string WinnerName;

};

struct stGameResult
{
	short GameRound = 0;
	short PlayerWinTimes = 0;
	short ComputerWinTimes = 0;
	short DrawTimes = 0;
	enWinner GameWinner;
	string WinnerName;
};

enWinner WhoWonTheRound(stRoundInfo RoundInfo)
{
	if (RoundInfo.PlayerChoice == RoundInfo.ComputerChoice)
	{
		return enWinner::Draw;
	}
	switch (RoundInfo.PlayerChoice)
	{
	case enGameChoice::Stone:
		if (RoundInfo.ComputerChoice == enGameChoice::Paper)
		{
			return enWinner::Computer;
		}
		break;
	case enGameChoice::Paper:
		if (RoundInfo.ComputerChoice == enGameChoice::Scissor)
		{
			return enWinner::Computer;
		}
		break;
	case enGameChoice::Scissor:
		if (RoundInfo.ComputerChoice == enGameChoice::Stone)
		{
			return enWinner::Computer;
		}
		break;
	}

	return enWinner::Player;
}

void SetWinnerScreenColor(enWinner Winner)
{
	switch (Winner)
	{
	case enWinner::Player:
		system("color 2F");
		break;
	case enWinner::Computer:
		system("color 4F");
		cout << "\a";
		break;
	case enWinner::Draw:
		system("color 6F");
		break;
	}
}

enGameChoice PlayerChoice()
{
	int Choice = 1;
	do
	{
		cout << "\nYour choice : [1]Paper, [2]Stone, [3]Scissor ? ";
		cin >> Choice;
	} while (Choice < 1 || Choice > 3);
	return (enGameChoice)Choice;
}

enGameChoice ComputerChoice()
{
	return (enGameChoice)RandomNumber(1, 3);
}

string ChoiceName(enGameChoice Choice)
{
	string arrChoiceName[3] = { "Paper","Stone","Scissor" };
	return arrChoiceName[Choice - 1];
}

string WinnerName(enWinner Winner)
{
	string arrWinner[3] = { "Player","Computer","Draw" };
	return arrWinner[Winner - 1];
}

void PrintRoundResult(stRoundInfo RoundInfo)
{
	cout << "_________Round[" << RoundInfo.RoundNumber << "]_________\n";
	cout << "\nPlayer Choice : " <<
		ChoiceName(RoundInfo.PlayerChoice);
	cout << "\nComputer Choice : " <<
		ChoiceName(RoundInfo.ComputerChoice);
	cout << "\nRound Winner : " << RoundInfo.WinnerName << endl;
	cout << "==================================\n";
	SetWinnerScreenColor(RoundInfo.Winner);
}

enWinner WhoWonTheGame(short PlayerWinTimes, short ComputerWinTimes)
{
	if (PlayerWinTimes > ComputerWinTimes)
	{
		return enWinner::Player;
	}
	else if (ComputerWinTimes > PlayerWinTimes)
		return enWinner::Computer;
	else
		return enWinner::Draw;
}

string Taps(short NumberOfTaps)
{
	string t = "";
	for (int i = 1; i <= NumberOfTaps; i++)
	{
		t = t + "\t";
		cout << t;
	}
	return t;
}

void ShowGameOverScreen()
{
	cout << Taps(2) << "----------------------------------\n";
	cout << Taps(2) << "         +++Game Over+++          \n";
	cout << Taps(2) << "----------------------------------\n\n";
}

short ReadHowManyRounds()
{
	short GameRounds = 1;
	do
	{
		cout << "How Many Rounds Do You Want To Play 1 To 10\n";
		cin >> GameRounds;
	} while (GameRounds < 1 || GameRounds > 10);
	return GameRounds;
}

stGameResult FillGameResult(int GameRounds, short PlayerWinTimes, short ComputerWinTimes, short DrawTimes)
{
	stGameResult GameResult;
	GameResult.GameRound = GameRounds;
	GameResult.PlayerWinTimes = PlayerWinTimes;
	GameResult.ComputerWinTimes = ComputerWinTimes;
	GameResult.DrawTimes = DrawTimes;
	GameResult.GameWinner = WhoWonTheGame(PlayerWinTimes, ComputerWinTimes);
	GameResult.WinnerName = WinnerName(GameResult.GameWinner);
	return GameResult;
}

stGameResult PlayGame(short HowManyRounds)
{
	stRoundInfo RoundInfo;
	short PlayerWinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;
	for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
	{
		cout << "Game Round [" << GameRound << "] begins: \n";
		RoundInfo.RoundNumber = GameRound;
		RoundInfo.PlayerChoice = PlayerChoice();
		RoundInfo.ComputerChoice = ComputerChoice();
		RoundInfo.Winner = WhoWonTheRound(RoundInfo);
		RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);

		// Increas win / draw counter
		if (RoundInfo.Winner == enWinner::Player)
			PlayerWinTimes++;
		else if (RoundInfo.Winner == enWinner::Computer)
			ComputerWinTimes++;
		else
			DrawTimes++;
		PrintRoundResult(RoundInfo);
	}
	return FillGameResult(HowManyRounds, PlayerWinTimes, ComputerWinTimes, DrawTimes);
}

void ShowFinalGameResult(stGameResult GameResult)
{
	cout << Taps(2) << "         [Game Result]         \n";
	cout << Taps(2) << "Game Round \t: " <<
		GameResult.GameRound << endl;
	cout << Taps(2) << "Player Win Times \t: " <<
		GameResult.PlayerWinTimes << endl;
	cout << Taps(2) << "Computer Win Times \t: " <<
		GameResult.ComputerWinTimes << endl;
	cout << Taps(2) << "Draw Times \t: " <<
		GameResult.DrawTimes << endl;
	cout << Taps(2) << "Final Winner \t: " <<
		GameResult.WinnerName << endl;

	SetWinnerScreenColor(GameResult.GameWinner);

}

void ResetScreen()
{
	system("cls");
	system("color 0F");
}

void StartGame()
{
	char PlayAgain = 'Y';

	do
	{
		ResetScreen();
		stGameResult GameResult = PlayGame(ReadHowManyRounds());
		ShowGameOverScreen();
		ShowFinalGameResult(GameResult);

		cout << "Do You Want To Play Again? [Y / N]: ";
		cin >> PlayAgain;
	} while (PlayAgain == 'Y' || PlayAgain == 'y');
}

int main()
{
	srand((unsigned)time(NULL));

	StartGame();

	return 0;
}