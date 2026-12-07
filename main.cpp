/*********************************************************************************************
Section.......:Section 1-9:00 A.M.
Program.......:MathTutorV5
Programmers...:Carmela Egbuonu and Dean Young
Date..........:2026.12.07
GitHub Report.:https://github.com/carmelaegbuonu/MathTutorV6
Description...:The Super Simple Math Tutor Version 5 is an interactive math program designed for
              children to improve their math skills in a fun way. It creates random allQuestions using
              addition, subtraction, multiplication, and division and lets them keep practicing
              until they choose to quit. The program:

- Asks for the user's name and displays a personal welcome message.
- Generates random math allQuestions using one of four math operations.
- Starts the user at Level 1 with numbers ranging from 1 to 10.
- Gives the user up to three attempts to answer each question correctly.
- Checks answers and shows how many attempts remain after a wrong answer.
- Counts a question as correct when answered within the allowed attempts, or incorrect
  when all three attempts have been used.
- Moves the user up one level after three correctly answered allQuestions and increases
  the number range by 10.
- Moves the user down one level after three incorrectly answered allQuestions, decreasing
  the range by 10 without going below Level 1.
- Asks if the user wants another question and checks for a valid yes or no response.
- Repeats the allQuestions if the user continues or displays a goodbye message if they quit.
- Added vectors in vectors to store information inorder to give the user a summary.
- Allows the user to save and load their game.
- Displays the number of questions saved or loaded.
- Uses a reusable function for yes or no questions.
- Uses exception handling to handle errors.
**********************************************************************************************/


#include <iostream> //Allows the program to display output and receive user's input
#include <string>   //Allows the use oof strings to store the user's name and responses
#include <cstdlib>  //For generating random numbers
#include <vector>   //Allows vectors to store completed math allQuestions
#include <ctime>    //Allows the use of time() to seed the random number generator
#include <limits>   //Allows the use of numeric_limits to clear unwanted input
#include <stdexcept> //Allows throwing run time errors

#include "math_tutor.h" // Header file with all the function prototypes

using namespace std;

int main() {
    //Declare and initialize the variables for the user and math allQuestions
    string userName = "unknown";

    string userInput = "?";

    //Track correct and incorrect answers, math levels and level ranges
    int totalCorrect = 0;
    int totalIncorrect = 0;
    int mathLevel = 1;

    //initialize/ seeding the random number generator using the current time
    srand(time(0));

    //Store all completed math allQuestions in a 2D vector
    vector<vector<int> > allQuestions;

    DisplayGameIntro();

    userName = GetUserName();

    //Load the previous game using try-catch
    try {
        mathLevel = LoadPreviousGame(allQuestions);
    } catch (runtime_error &e) {
        cout << "ERROR: " << e.what() << endl;
    }

    //Begin the main loop to generate allQuestions
    do {
        vector<int> currentQuestion;//define the vector outside the try block

        try {
            currentQuestion = GenerateRandomQuestion(mathLevel);
        } catch (runtime_error &excpt) {
            cout << endl;
            cout << excpt.what() << endl; //display the error
            return -1;//end the program nicely :)
        }

        bool isCorrect = GiveThreeAttempts(currentQuestion);

        //Allow the user up to three attempts to answer each allQuestions
        if (isCorrect) {
            totalCorrect++;
        } else {
            totalIncorrect++;
        }

        //Adds the completed question to the 2D vector
        allQuestions.push_back(currentQuestion);

        CheckForLevelChange(totalCorrect, totalIncorrect, mathLevel);

        //clear the leftover input from the previous math answer
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        userInput = YesNoQuestion("Do you want to play again? (y/yes/n/no): ");

        //repeats the maths allQuestions if the user chooses yes or y
    } while (userInput == "yes" || userInput == "y");
    //End of do-while

    //Display goodbye message if user chooses to quit
    cout << endl;
    cout << "Goodbye, " << userName << "!" << endl;

    DisplaySummaryReport(allQuestions);

    //Save current game using try-catch
    try
    {
        SaveCurrentGame(allQuestions);
    }
    catch (runtime_error &e)
    {
        cout << endl;
        cout << e.what() << endl;
    }

    return 0;
}


