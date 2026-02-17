#include <iostream> 
#include <cstdlib>
#include <ctime>
using namespace std;

enum enQuestionsLevel { Easy = 1, Med = 2, Hard = 3, Mix = 4 };

enum enOperationType { Add = 1, Sub = 2, Mul = 3, Div = 4, MixOp = 5 };

struct stQuestion
{
	int Number1 = 0;
	int Number2 = 0;
	enQuestionsLevel QuestionLevel;
	enOperationType OperationType;
	int CorrectAnswer = 0;
	int PlayerAnswer = 0;
	bool AnswerResult = false;
};
struct stQiuzz
{
	stQuestion QuestionList[100];
	short NumberOfQuestions;
	enQuestionsLevel QuestionsLevel;
	enOperationType OpType;
	short NumberOfWrongAnswers = 0;
	short NumberOfRightAnswers = 0;
	bool isPass = false;
};

int RandomNumber(int From, int To)
{
	int randNum = rand() % (To - From + 1) + From;
	return randNum;
}
short ReadHowManyQuestions()
{
	short QuestionNum = 1;
	do
	{
		cout << "How many question do you want to answer ?";
		cin >> QuestionNum;
	} while (QuestionNum <= 0);

	return QuestionNum;
}
enQuestionsLevel ReadQuestionsLevel()
{
	short Level = 1;
	do
	{
		cout << "Enter Questions Level [1] Easy, [2] Med, [3] Hard, [4] Mix ?";
		cin >> Level;
	} while (Level < 1 || Level>4);

	return (enQuestionsLevel)Level;
}
enOperationType ReadOperationType()
{
	short OP = 1;
	do
	{
		cout << "Enter Operation Type [1] Add, [2] Sub, [3] Mul, [4] Div, [5] Mix ? ";
		cin >> OP;

	} while (OP < 1 || OP >5);

	return (enOperationType)OP;
}

int SimpleCalculate(int Num1, int Num2, enOperationType Operation)
{
	switch (Operation)
	{
	case Add:
		return Num1 + Num2;
		break;
	case Sub:
		return Num1 - Num2;
		break;
	case Mul:
		return Num1 * Num2;
		break;
	case Div:
		return Num1 / Num2;
		break;
	default:
		return Num1 + Num2;
		break;
	}
}
string GetOpTypeSymbol(enOperationType OpType)
{
	switch (OpType)
	{
	case enOperationType::Add:
		return "+";
	case enOperationType::Sub:
		return "-";
	case enOperationType::Mul:
		return "x";
	case enOperationType::Div:
		return "/";
	default:
		return "Mix";
	}
}

short GetPlayerAnswer()
{
	short Number = 0;
	cin >> Number;
	return Number;
}
stQuestion GenerateQuestion(enQuestionsLevel Level, enOperationType Operation)
{
	stQuestion Question;
	if (Level == enQuestionsLevel::Mix)
	{
		Level = (enQuestionsLevel)RandomNumber(1, 3);
	}
	if (Operation == enOperationType::MixOp)
	{
		Operation = (enOperationType)RandomNumber(1, 4);
	}

	Question.OperationType = Operation;

	switch (Level)
	{
	case Easy:
		Question.Number1 = RandomNumber(1, 10);
		Question.Number2 = RandomNumber(1, 10);

		Question.CorrectAnswer = SimpleCalculate(Question.Number1, Question.Number2, Question.OperationType);
		Question.QuestionLevel = Level;
		return Question;
		break;
	case Med:
		Question.Number1 = RandomNumber(10, 50);
		Question.Number2 = RandomNumber(10, 50);

		Question.CorrectAnswer = SimpleCalculate(Question.Number1, Question.Number2, Question.OperationType);
		Question.QuestionLevel = Level;
		return Question;
		break;
	case Hard:
		Question.Number1 = RandomNumber(50, 100);
		Question.Number2 = RandomNumber(50, 100);

		Question.CorrectAnswer = SimpleCalculate(Question.Number1, Question.Number2, Question.OperationType);
		Question.QuestionLevel = Level;
		return Question;
		break;
	case Mix:
		Question.Number1 = RandomNumber(50, 100);
		Question.Number2 = RandomNumber(50, 100);

		Question.CorrectAnswer = SimpleCalculate(Question.Number1, Question.Number2, Question.OperationType);
		Question.QuestionLevel = Level;
		return Question;
		break;
	}
	return Question;
}
void SetWinnerScreenColor(bool Right)
{
	if (Right)
	{
		system("color 2F");  // Green
	}
	else
	{
		system("color 4F"); //Red
		cout << "\a";
	}
}
void GenerateQuizzQuestions(stQiuzz& Quizz)
{
	for (short Question = 0; Question < Quizz.NumberOfQuestions; Question++)
	{
		Quizz.QuestionList[Question] = GenerateQuestion(Quizz.QuestionsLevel, Quizz.OpType);
	}
}
void PrintQuestions(stQiuzz& Quizz, short QuestionNumber)
{
	cout << "\n" << "Question[" << QuestionNumber + 1 << "/" << Quizz.NumberOfQuestions << "]" << endl;
	cout << Quizz.QuestionList[QuestionNumber].Number1 << endl;
	cout << Quizz.QuestionList[QuestionNumber].Number2 << " ";
	cout << GetOpTypeSymbol(Quizz.QuestionList[QuestionNumber].OperationType) << endl;
	cout << "--------\n";
}
void CorrectTheQuestionAnswer(stQiuzz& Quizz, short QuestionNumber)
{
	if (Quizz.QuestionList[QuestionNumber].CorrectAnswer != Quizz.QuestionList[QuestionNumber].PlayerAnswer)
	{
		Quizz.NumberOfWrongAnswers++;
		Quizz.QuestionList[QuestionNumber].AnswerResult = false;
		cout << "Wrong Answer :-(\n";
		cout << "The Right Answer is : " << Quizz.QuestionList[QuestionNumber].CorrectAnswer << endl;
	}
	else
	{
		Quizz.NumberOfRightAnswers++;
		Quizz.QuestionList[QuestionNumber].AnswerResult = true;
		cout << "Correct Answer :-)\n";
	}
	cout << endl;

	SetWinnerScreenColor(Quizz.QuestionList[QuestionNumber].AnswerResult);
}
void AskAndCorrectQuestionListAnswer(stQiuzz& Quizz)
{
	for (short QuestionNumber = 0; QuestionNumber < Quizz.NumberOfQuestions; QuestionNumber++)
	{
		PrintQuestions(Quizz, QuestionNumber);
		Quizz.QuestionList[QuestionNumber].PlayerAnswer = GetPlayerAnswer();
		CorrectTheQuestionAnswer(Quizz, QuestionNumber);
	}
	Quizz.isPass = (Quizz.NumberOfRightAnswers >= Quizz.NumberOfWrongAnswers);
}
string GetFinalResultsText(bool Pass)
{
	if (Pass)
		return "Pass :-)";
	else
		return "Fail :-(";
}
string GetQuestionalLevelText(enQuestionsLevel Level)
{
	string ArrQuestionalLevelText[4] = { "Easy","Med","Hard","Mix" };
	return ArrQuestionalLevelText[Level - 1];
}
void PrintQuizzResults(stQiuzz& Quizz)
{
	cout << "\n";
	cout << "-------------------------------\n";
	cout << "Final Result is : " << GetFinalResultsText(Quizz.isPass) << endl;
	cout << "-------------------------------\n";
	cout << "Number Of Questions     : " << Quizz.NumberOfQuestions << endl;
	cout << "Questions Level         : " << GetQuestionalLevelText(Quizz.QuestionsLevel) << endl;
	cout << "Operation Type          : " << GetOpTypeSymbol(Quizz.OpType) << endl;
	cout << "Number Of Right Answer  : " << Quizz.NumberOfRightAnswers << endl;
	cout << "Number Of Wrong Answer  : " << Quizz.NumberOfWrongAnswers << endl;
	cout << "-------------------------------\n";
}
void PlayMathGame()
{
	stQiuzz Quizz;
	Quizz.NumberOfQuestions = ReadHowManyQuestions();
	Quizz.QuestionsLevel = ReadQuestionsLevel();
	Quizz.OpType = ReadOperationType();


	GenerateQuizzQuestions(Quizz);
	AskAndCorrectQuestionListAnswer(Quizz);
	PrintQuizzResults(Quizz);

}
void ResetScreen()
{
	system("cls");  //clean screen  
	system("color 0f"); // Red
}
void StartGame()
{
	char PlayAgain = 'Y';

	do
	{
		ResetScreen();
		PlayMathGame();

		cout << endl << "Do you want to play again ? Y/N?";
		cin >> PlayAgain;
	} while (PlayAgain == 'Y' || PlayAgain == 'y');
}

int main()
{
	srand((unsigned)time(NULL));

	StartGame();

	return 0;
}