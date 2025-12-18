#include <iostream>
#include<cmath>
#include <string>
#include<cstdlib>
using namespace std;

void cleardebugConsol() {
	system("cls");
	system("color 0F");
};

int RandomNumber(int from, int to) {
	int RandomN = rand() % (to - from + 1) + from;
	return RandomN;
}

short GetHowManyQuestions() {
	short question = 0;
	do {
		cout << "How many questions do you want to answer? ";
		cin >> question;
	} while (question < 1 || question>20);
	return question;
}

enum enQusetionsLevel{Easy=1,Mid=2,Hard=3,Mix1=4};
enum enOperationType { Add = 1 , Sub =2 , Mul = 3, Div =4 , Mix2 = 5 };

struct stInfoForQuestion {
	short Numofquestion = 0;
	enQusetionsLevel level;
	int FirstNum = 0;
	int SecondNum = 0;
	string OperationSignForFinalReuslt = "";
	string OperationSignInsideTheSum = " ";
	enOperationType OpType;
	int UserAnswer = 0;
	int RightAnswer = 0;
};

struct stFinalResults{
	short NumberOfQuestions = 0;
	enQusetionsLevel QuestionsLevel;
	enOperationType OpT;
	short NumbersOfRightAnswers = 0;
	short NumbersOfWrongAnswers = 0;
};

enQusetionsLevel AskUserAboutLevel() {
	short level;
	do {
		cout << "Enter question level : " << "[1] Easy . [2] Mid . [3] Hard . [4] Mix ? ";
		cin >> level;
	} while (level < 1 || level>4);
	return (enQusetionsLevel)level;
}
enOperationType AskUserAboutOperationType() {
	short Type;
	do {
		cout << "Enter Operation type : " << "[1] add . [2] sub . [3] mul . [4] div . [5] Mix ? ";
		cin >> Type;
	} while (Type < 1 || Type>5);
	return (enOperationType)Type;
}


string ConvertLevel(enQusetionsLevel level) {
	string ArrayOflevel[4] = { "Easy","Mid","Hard","Mix" };
	return ArrayOflevel[level - 1];
}

string ConvertOperationType(enOperationType type) {
	string ArrayOfType[5] = { "Add" , "Sub" , "Mul" , "Div" ,"Mix" };
	return ArrayOfType[type - 1];
}

int FillWithRandomNumber(enQusetionsLevel level) {
	if (level == enQusetionsLevel::Mix1) {
		return RandomNumber(1,100);
	}
	switch (level) {
	case Easy:
		return RandomNumber(1,10);
	case Mid:
		return RandomNumber(1, 50);
	case Hard:
		return RandomNumber(10, 100);
	}
	return RandomNumber(1, 10);
}


string ConvertTypetoCharInTheSumOperation(enOperationType type) {
	string ArrayOfChar[4] = { "+","-","*","/" };
    return ArrayOfChar[type-1];

}


int MakeTheOperation(enOperationType Operat,int num1,int num2) {

	switch (Operat) {
	case enOperationType::Add:
			return num1 + num2;
	case enOperationType::Sub:
		return num1 - num2;
	case enOperationType::Mul:
		return num1 * num2;
	case enOperationType::Div:
		while (num2 == 0) {
			num2 = FillWithRandomNumber(Easy);
		}
		return num1 / num2;
	}
	return 0;
}


void PrintGameRound(stInfoForQuestion info) {
	cout << endl << info.FirstNum << endl;
	cout << info.SecondNum <<" ";
	cout<<info.OperationSignInsideTheSum << endl;
	cout << "------------" << endl;

}



void ScreenColorChanger(int color) {
	if (color == 0) {
		system("color 0F");
	}
	else if (color == 1) {
		system("color 2F");
	}
	else {
		system("color 4F");
	}
}

stFinalResults FillFinalResults(int Ranswer,int Wrganswer, stInfoForQuestion info) {
	stFinalResults Result;
	Result.NumberOfQuestions = info.Numofquestion;
	Result.NumbersOfRightAnswers = Ranswer;
	Result.NumbersOfWrongAnswers = Wrganswer;
	Result.OpT = info.OpType;
	Result.QuestionsLevel = info.level;
	return Result;
}


stFinalResults StartTheGame(short HowManyQuestions) {
	stInfoForQuestion FillQuestion;
	int color1 = 0;
	short Rightanswer = 0, WorngAnswer = 0;
	FillQuestion.level = AskUserAboutLevel();
	FillQuestion.OpType = AskUserAboutOperationType();
	FillQuestion.OperationSignForFinalReuslt = ConvertOperationType(FillQuestion.OpType);
	for (short question = 1; question <= HowManyQuestions; question++) {
		cout << "\nQuestion [" << question << "/" << HowManyQuestions << "]"<<endl;
		enOperationType opt = FillQuestion.OpType;
		if (opt == enOperationType::Mix2) {
			opt = (enOperationType)RandomNumber(1, 4);
		}
		FillQuestion.OperationSignInsideTheSum = ConvertTypetoCharInTheSumOperation(opt);
		FillQuestion.Numofquestion = question;
		FillQuestion.FirstNum = FillWithRandomNumber(FillQuestion.level);
		FillQuestion.SecondNum = FillWithRandomNumber(FillQuestion.level);
		FillQuestion.RightAnswer = MakeTheOperation(opt, FillQuestion.FirstNum, FillQuestion.SecondNum);
		PrintGameRound(FillQuestion);
		cin >> FillQuestion.UserAnswer;

		if (FillQuestion.UserAnswer == FillQuestion.RightAnswer){
			color1 = 1;
			cout << "RightAnswer :-)"<<endl<<endl;
			Rightanswer++;
		}
		else {
			color1 = 2;
			cout << "Wrong answer :-(" << endl;
			cout << "The Right anwer is " << FillQuestion.RightAnswer << endl<<endl;
			WorngAnswer++;
		}
		ScreenColorChanger(color1);
	}
	return FillFinalResults(Rightanswer, WorngAnswer, FillQuestion);

}

void GameOverScreen(stFinalResults finalR) {
	int color = 0;
	cout << "\n______________________________\n\n";
	if (finalR.NumbersOfRightAnswers >= finalR.NumbersOfWrongAnswers) {
		color = 1;
		cout << "\n Final Results is Pass :-)\n";
	}
	else {
		color = 2;
		cout << "\n Final Results is fail :-(\n";
	}
	cout << "\n______________________________\n\n";
	ScreenColorChanger(color);
}

void PrintFinalResult(stFinalResults final) {
	cout << "Number of Questions : " << final.NumberOfQuestions<<endl;
	cout << "Question level : " << ConvertLevel(final.QuestionsLevel)<<endl;
	cout << "Optype : " << ConvertOperationType(final.OpT)<<endl;
	cout << "Number Of Right answers : " << final.NumbersOfRightAnswers << endl;
	cout << "Number Of Wrong answers : " << final.NumbersOfWrongAnswers << endl;
	cout << "________________________________\n";
}


void PlayeTheGame() {
	char PlayeAgain='Y';
	do {
		cleardebugConsol();
		stFinalResults final = StartTheGame(GetHowManyQuestions());
		GameOverScreen(final);
		PrintFinalResult(final);
		cout << "Do You want to play again (Y/N) ?";
		cin >> PlayeAgain;
	} while (PlayeAgain == 'Y' || PlayeAgain == 'y');

}

int main() {
	srand((unsigned)time(NULL));
	PlayeTheGame();
	
	return 0;
}