/*********************************************************************************************
Section.......:Section 1-9:00 A.M.
Program.......:MathTutorV5
Programmers...:Carmela Egbuonu and Amber Vinsonhaler
Date..........:11/20/2026
GitHub Report.:https://github.com/carmelaegbuonu/MathTutorV6
Description...:The header file for Math Tutor V5 with all the function prototypes.
**********************************************************************************************/

#ifndef MATHTUTORV5_MATH_TUTOR_H
#define MATHTUTORV5_MATH_TUTOR_H
#include <vector>
#include <string>
using namespace std;

void DisplayGameIntro();
string GetUserName();
vector<int> GenerateRandomQuestion(int mathLevel);
int GetNumericValue();
bool GiveThreeAttempts(vector<int> &currentQuestion);
void CheckForLevelChange(int &totalCorrrect, int &totalIncorrect, int &mathLevel);
string YesNoQuestion(string question);
void DisplaySummaryReport(const vector<vector<int> > &allQuestions);
void SaveCurrentGame(const vector<vector<int> > &allQuestions);
int LoadPreviousGame(vector<vector<int>> &allQuestions);


#endif //MATHTUTORV5_MATH_TUTOR_H
