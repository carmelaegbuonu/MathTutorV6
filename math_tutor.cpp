/*************************************************************************************
 *Programmer: Carmela Egbuonu and Amber Vinsonhaler
 *Date      : 20.11.2026
 *GitHub URL: https://github.com/carmelaegbuonu/MathTutorV6
 *Description: The function file for all the Math Tutor function other than main
 *************************************************************************************/

#include <iostream> //Allows the program to display output and receive user's input
#include <string>   //Allows the use oof strings to store the user's name and responses
#include <cstdlib>  //For generating random numbers
#include <cctype>   //Provides tolower() to convert characters to lowercase
#include <limits>   //Allows numeric_limits to clear unwanted input
#include <vector>   //Allows vectors to store completed math allQuestions
#include <iomanip>  //Alows setw() to format the summary report
#include <fstream>  //Allows readind and writing files
#include <stdexcept>//Allows throwing run time errors

using namespace std;

//Define constants for the maximum attempts and level range changes
const int MAX_ATTEMPTS = 3;
const int LEVEL_RANGE_CHANGE = 10;

//Create a global constant variable with the math tutor file name
const string FILE_NAME = "mathtutor.txt";

//define the four types of math operations using an enumeration
enum MathType { MT_ADD = 1, MT_SUB, MT_MULT, MT_DIV };

/*******************************************************************
 *Displays the game header, ASCI art, and jokes
 *Params: None
 *Return: Void
 *******************************************************************/
void DisplayGameIntro() {
    cout << "**********************************************************" << endl;
    cout << "    __  __       _   _       _____      _                  " << endl;
    cout << "   |  \\/  | __ _| |_| |__   |_   _|   _| |_ ___  _ __     " << endl;
    cout << "   | |\\/| |/ _` | __| '_ \\    | || | | | __/ _ \\| '__| " << endl;
    cout << "   | |  | | (_| | |_| | | |   | || |_| | || (_) | |    " << endl;
    cout << "   |_|  |_|\\__,_|\\__|_| |_|   |_| \\__,_|\\__\\___/|_|    " << endl;
    cout << "**********************************************************" << endl;
    cout << "#         Welcome to the Super Simple Math Tutor         #" << endl;
    cout << "**********************************************************" << endl;

    // States silly math jokes like facts
    cout << endl;
    cout << "   Fun Silly Math Facts:" << endl;
    cout << endl;
    cout << "       + A math Teachers favorite dessert is pie" << endl;
    cout << "       + A math teacher is like a pirate they are looking for x" << endl;
    cout << "       + A math book is always crying because it has so many problems" << endl;
    cout << "       + The first three digits of pi spell pie when looked at backwords " << endl;

    //Ask for the user's name using getline to allow spaces
    cout << endl;
    return;
}

/******************************************************************************************************************
 * Get the user's name, welcome the user, and return the user's name.
 * Params: None
 * Return: The user's name
 ******************************************************************************************************************/
string GetUserName() {
    string userName = "?";

    cout << "What is your name? ";
    getline(cin, userName);

    //Welcome the user
    cout << "Welcome " << userName << "!" << endl;

    return userName;
}

/******************************************************************************************************************
 * use the math level to generate a random question
 * Params: math level
 * Return: A complete question
 ******************************************************************************************************************/
vector<int> GenerateRandomQuestion(int mathLevel) {
    int leftNum = 0;
    int rightNum = 0;
    char mathSymbol = '?';
    int correctAnswer = 0;
    int temp = 0;
    MathType mathType = MT_ADD;
    string userInput = "?";

    //Track correct and incorrect answers, math levels and level ranges
    int levelRange = LEVEL_RANGE_CHANGE;

    //Generate two random numbers based on the current level range
    leftNum = rand() % levelRange + 1;
    rightNum = rand() % levelRange + 1;

    //Randomly select one of the four math operations and convert the generated integer to the MathType enumeration
    mathType = static_cast<MathType>(rand() % 4 + 1);

    //Use the selected math operation to set the symbol and correct answer
    switch (mathType) {
        //Addition
        case MT_ADD:
            mathSymbol = '+';
            correctAnswer = leftNum + rightNum;
            break;

        //Subtraction
        case MT_SUB:
            mathSymbol = '-';

            //Switch the numbers so the answer is not negative
            if (leftNum < rightNum) {
                temp = leftNum;
                leftNum = rightNum;
                rightNum = temp;
            } //End of if for swapping numbers

            correctAnswer = leftNum - rightNum;
            break;

        //Multiplication
        case MT_MULT:
            mathSymbol = '*';
            correctAnswer = leftNum * rightNum;
            break;

        //Division
        case MT_DIV:
            mathSymbol = '/';

            //Set up the division so the answer is a whole number
            correctAnswer = leftNum;
            leftNum = leftNum * rightNum;;
            break;

        //show an error message if the math operation is invalid
        default:
            cout << "Wrong math type!" << endl;
            cout << "Contact Debbie to for any inquiries" << endl;
            throw runtime_error(string("Invalid math operation: ") + mathSymbol);
            break;
    } //End of switch for math operations

    //Store the information for the current math question in a currentQuestion
    return {mathLevel, leftNum, mathSymbol, rightNum, correctAnswer};
} // End off generate a random question

/******************************************************************************************************************
*Loop until the user inputs a numeric value and return the value
* Params: None
* Return: The user's numeric input
 ******************************************************************************************************************/
int GetNumericValue() {
    int userAnswer = 0;

    //validates the user's answer to ensure it is numeric
    while (!(cin >> userAnswer)) {
        cin.clear(); //clear the cin error flag
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); //ignore the max input, up to '\n'

        //Ask the user to enter a valid number
        cout << "Invalid input!" << endl;
        cout << "Please enter a number: " << endl;
    } //end of userAnswer while loop

    return userAnswer;
} // end of GetNumericValue

/***********************************************************************************************************************
 * Gives the user three attempts to answer a math question using a for loop.
 * Also pushes the number of attempts onto the currentQuestion vector.
 * Params: Vector containing the current math question.
 * Return: True if the answer is correct, false otherwise.
 **********************************************************************************************************************/
bool GiveThreeAttempts(vector<int> &currentQuestion) {
    bool isCorrect = false;
    int userAnswer = 0;

    int mathLevel = currentQuestion.at(0);
    int leftNum = currentQuestion.at(1);
    char mathSymbol = static_cast<char>(currentQuestion.at(2));
    int rightNum = currentQuestion.at(3);
    int correctAnswer = currentQuestion.at(4);

    //Allow the user up to three attempts to answer each allQuestions
    for (int attempt = 1; attempt <= MAX_ATTEMPTS; attempt++) {
        //Display the math question and current level
        cout << "Level " << mathLevel << endl;
        cout << "What is " << leftNum << mathSymbol << rightNum << "? ";

        userAnswer = GetNumericValue();

        //check whether the user's answer is correct
        if (userAnswer == correctAnswer) {
            isCorrect = true;
            //Store the attempt number when the answer is correct
            currentQuestion.push_back(attempt);

            cout << "Hooray!" << endl; //Congratulate the user and add one to their total correct answer count
            break;
        } else {
            //Let the user know their answer is wrong
            cout << "Womp Womp. Try again!" << endl;
            cout << endl;

            //Display the remaining attempts
            if (attempt < MAX_ATTEMPTS) {
                cout << "You have " << MAX_ATTEMPTS - attempt << " attempts left." << endl;
            } else {
                //show the correct answer when the user runs out of attempts
                cout << "You have no attempts left." << endl;
                cout << "The correct answer was " << correctAnswer << endl;

                currentQuestion.push_back(0); //Store 0 to indicate a question with no successful attempt
            } //closes the inner else for when attempts is greater than or equal to MAX_ATTEMPTS
        } //Closes the else for incorrect answers
    } //Closes the loop for three attempts

    return isCorrect;
} // End of GiveThreeAttempts

/***********************************************************************************************************************
 * Checks whether the user should level up or down.
 * Params: total correct, total incorrect, math level and level range.
 * Return: Void
 ************************************************************************************************************************/
void CheckForLevelChange(int &totalCorrect, int &totalIncorrect, int &mathLevel) {
    int levelRange = 0;

    //check whether the user should level up or down
    if (totalCorrect >= 3) {
        mathLevel++; //Move the user up one level and increase the number range by 10
        levelRange = mathLevel * LEVEL_RANGE_CHANGE;

        //Reset the total correct and incorrect answers for the new level
        totalCorrect = 0;
        totalIncorrect = 0;

        //Display the new level and number range
        cout << "Congrats, Level Up!" << endl;
        cout << endl;
        cout << "You are now on level " << mathLevel << endl;
        cout << "Your new number range is 1 to " << levelRange << endl;
        cout << endl;
    } else if (totalIncorrect >= 3 && mathLevel > 1) {
        //Move the user down one level and decrease the number range by 10
        //Make sure the user can not go below Level 1
        mathLevel--;
        levelRange = mathLevel * LEVEL_RANGE_CHANGE;

        //Reset the total correct and incorrect counts after leveling down
        totalCorrect = 0;
        totalIncorrect = 0;

        //Display the new level and range
        cout << "Level Down! You are now on level " << mathLevel << endl;
        cout << "Your new number range is 1 to " << levelRange << endl;
    } else {
        //Keeps the user at the current level if they have not reached three allQuestions yet
        cout << "You are still on the same level " << mathLevel << endl;
    } //End of if/else for changing levels

    return;
} // End of CheckForLevelChange

/******************************************************************************************************************
*Loop until the user inputs a yes or no answer and return the value
* Params: None
* Return: The user's string input
 ******************************************************************************************************************/
string YesNoQuestion(string question) {
    string userInput = "?";

    //loop set to true to always get a response from user
    //Keep asking until the user enters any of the appropriate response
    while (true) {
        //Asks user if they would like another math question
        cout << question;
        getline(cin, userInput);

        //change each letter in the user's response to lowercase
        for (int i = 0; i < userInput.size(); i++) {
            userInput.at(i) = tolower(userInput.at(i));
        } //End of for loop

        //Exits the validation loop if the user enters a valid response
        if (userInput == "yes" || userInput == "y" || userInput == "n" || userInput == "no") {
            break;
        } //End of if for checking the response

        //Let the user know if their response is invalid
        cout << "Invalid input!" << endl;
    } //End of while loop

    return userInput;
} //End of string to ask the user to play again

/******************************************************************************************************************
 *Display summary report at the end of the game
 *Params: 2D vector of allQuestions
 *Return: Void
 ******************************************************************************************************************/
void DisplaySummaryReport(const vector<vector<int> > &allQuestions) {
    //Declare and initialize the variables for the user and math allQuestions
    int leftNum = 0;
    int rightNum = 0;
    char mathSymbol = '?';
    int correctAnswer = 0;

    //Track correct and incorrect answers, math levels and level ranges
    int totalCorrect = 0;
    int totalIncorrect = 0;
    int mathLevel = 1;

    //Display the summary report after the user quits
    cout << "\n=========================================================" << endl;
    cout << "                   Summary Report                       " << endl;
    cout << "========================================================" << endl;
    cout << left << setw(13) << "Level" << right
            << setw(15) << "Question" << right
            << setw(25) << "Attempts" << endl;
    cout << "________   __________________________   _______________" << endl;

    //Set total correct and incorrect answers to zero
    totalCorrect = 0;
    totalIncorrect = 0;

    //loop through the 2D vector to display the allQuestions
    for (int i = 0; i < allQuestions.size(); i++) {
        //pull the current currentQuestion's data out into more readable variables
        mathLevel = allQuestions.at(i).at(0);
        leftNum = allQuestions.at(i).at(1);
        mathSymbol = static_cast<char>(allQuestions.at(i).at(2));
        rightNum = allQuestions.at(i).at(3);
        correctAnswer = allQuestions.at(i).at(4);
        int attempt = allQuestions.at(i).at(5);

        //Display the question with proper alignment
        cout << " " << setw(4) << right << mathLevel << "   " << setw(12) << right
                << leftNum << " " << mathSymbol << " " << setw(3) << left << rightNum
                << " = " << setw(4) << right << correctAnswer << " ";

        //display how many attempts it took to get correct answer
        if (attempt != 0) {
            cout << setw(17) << right << attempt << endl;
            totalCorrect++;
        } else //Displays the word incorrect if attempt = 0
        {
            cout << setw(21) << right << "Incorrect" << endl;
            totalIncorrect++;
        } //End the if-else block
    } //End of the for loop to display the allQuestions


    //Declare and initialize the total number of question and average correct answers
    int totalallQuestions = allQuestions.size();
    int averageCorrect = 0;

    //Calculate average correct answer if total number of allQuestions are greater than 0
    if (totalallQuestions > 0) {
        averageCorrect = totalCorrect * 100 / totalallQuestions;
    }

    //Display the summary totals
    cout << endl;
    cout << "Total allQuestions: " << setw(4) << right << totalallQuestions << endl;
    cout << "Total Correct" << setw(4) << right << ": " << setw(4) << right << totalCorrect << endl;
    cout << "Total Incorrect: " << setw(4) << right << totalIncorrect << endl;
    cout << "Average Correct: " << setw(4) << right << averageCorrect << endl;
} // end of display summary report

/***********************************************************************************************************************
 *Save current game to a text file
 *Params: 2D vector containing all questions
 *Return: void
 ***********************************************************************************************************************/
void SaveCurrentGame(const vector<vector<int> > &allQuestions) {

    string userInput = "?";
    ofstream outFS;

    //Ask the user if they would like to save their game
    cout << endl;
    userInput = YesNoQuestion("Do you want to save your game (y=yes | n=no)? ");

    //Return to main if the user does not want to save
    if (userInput == "n" || userInput == "no") {
        cout << "Save game cancelled." << endl;
        return;
    }
    cout << endl;
    cout << "Saving data: please wait..." << endl;

    //Open the file for writing
    outFS.open(FILE_NAME);

    //Throw an error if the file cannot be opened
    if (!outFS.is_open())
    {
        throw runtime_error ("Could not open file " + FILE_NAME + " for writing");
    }

    //Write each completed question to the file
    for (int i = 0; i < allQuestions.size(); i++)
    {
        outFS << allQuestions.at(i).at(0) << " "
              << allQuestions.at(i).at(1) << " "
              << allQuestions.at(i).at(2) << " "
              << allQuestions.at(i).at(3) << " "
              << allQuestions.at(i).at(4) << " "
              << allQuestions.at(i).at(5) << endl;
    }

    //Close the file after writing all questions
    outFS.close();

    if (outFS.fail()) {
        throw runtime_error("Error writing to " + FILE_NAME);
    }

    //Display how many questions were saved
    cout << endl;
    cout << allQuestions.size() << " questions saved to " << FILE_NAME << endl;
    cout << "Game saved successfully." << endl;

}
/***********************************************************************************************************************
 *Save current game to a text file
 *Params: 2D vector containing all questions
 *Return: void
 ***********************************************************************************************************************/
int LoadPreviousGame(vector<vector<int> > &allQuestions) {
    string userInput = "?";
    ifstream inFS;

    int mathLevel = 1;
    int leftNum = 0;
    int mathSymbol = 0;
    int rightNum = 0;
    int correctAnswer = 0;
    int attempt = 0;

    //Open the previous game file
    inFS.open(FILE_NAME);

    //Check whether a previous game exists
    if (!inFS.is_open()) {

        cout << "It looks like you have never played before." << endl;
        cout << "Good luck!" << endl;

        return mathLevel;
    }

    //Ask if the user wants to load their previous game
    cout << "It looks like you played this game before." << endl;

    userInput = YesNoQuestion("Would you like to load your previous game (y/yes/n/no)? ");

    //Check whether the user wants to cancel the load
    if (userInput == "n" || userInput == "no") {
        cout << "Your progress has been reset!" << endl;
        inFS.close();
        return mathLevel;
    }

    //Tell the user that the game is being loaded
    cout << endl;
    cout << "Loading game, please wait..." << endl;

    //Read one question at a time from the file
    while (inFS >> mathLevel >> leftNum >> mathSymbol>> rightNum >> correctAnswer >> attempt)
    {
        allQuestions.push_back({mathLevel, leftNum, mathSymbol, rightNum, correctAnswer, attempt});
    }

    //Check whether the file was read successfully to the end
    if (!inFS.eof()) {
        throw runtime_error("Unable to read the previous game file!");
    }

    //Close the file
    inFS.close();

    //Display a summary of how many questions were loaded
    cout << allQuestions.size() << " questions were successfully loaded!" << endl;

    return mathLevel;
}


