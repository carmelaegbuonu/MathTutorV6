# Silly Simple Math Tutor

This is a Super Simple Math Tutor for young children.

<b>Table of Content</b>
- [Version 1: Console in/out](#version-1)
- [Version 2: Branching](#version-2-)
- [Version 3: Looping](#version-3)
- [Version 4: Vectors](#version-4-)
- [version 5: Functions](#version-5-)
- [Version 6: File I/O and Exceptions](#version-6)

## Version 1
**Maintainers**  
[@marisamiller](https://github.com/marisamiller7) Marisa Miller  
[@carmelaegbuonu](https://github.com/carmelaegbuonu) Carmela Egbuonu

**New Features**  
- Displays the program header
- Displays some silly and fun math jokes
- Gets the users name
- Welcomes the user to the math tutor
- Gives the user a simple math question
- Gets the user's answer

**New Concepts**  
- Includes and namespace  
- declare and initialize variables  
- cin and cout  

**Console Output**  
---  
![Intro](Assets/MathTutorV1_Intro.png)   

[Back to Top](#silly-simple-math-tutor)

---  

## Version 2  
**Maintainers**  
[@TerryHofaker](https://github.com/TerryHofaker) Terry Hofaker  
[@carmelaegbuonu](https://github.com/carmelaegbuonu) Carmela Egbuonu  
[@mysticalty8-dot ](https://github.com/mysticalty8-dot) Tiquan Palmer

**New Features**  
- Gives the user a simple random math question  
- Checks the users answer  
- Says if they are wrong or right
- Says goodbye to the user  

**New Concepts**  
- Basic math operations
- Random number generation using rand()
- Seeding the random number generator using srand(time(0))
- Modulus operator (%)
- switch statements
- case, break and default
- if and else statements
- Using a temporary variable to swap values
- Checking user input against the correct answer
- Exit statuses (return 0 and return -1)  

**Console Output**  
---
## Correct Answer  

![Correct Answer](Assets/MathTutorV2_CorrectAnswer.png)   

[Back to Top](#silly-simple-math-tutor)

--- 
## Incorrect Answer  

![Incorrect Answer](Assets/MathTutorV2_IncorrectAnswer.png)  

[Back to Top](#silly-simple-math-tutor)

---  
## Invalid Variable  

![Invalid Variable](Assets/MathTutorV2_InvalidVariable.png)  

[Back to Top](#silly-simple-math-tutor)



## Version 3
**Maintainers**  
[@TerryHofaker](https://github.com/TerryHofaker) Terry Hofaker  
[@carmelaegbuonu](https://github.com/carmelaegbuonu) Carmela Egbuonu

**New Features**  
- Gives the user up to three attempts to answer each question correctly.  
- Validates the user's input.  
- Displays the number of remaining attempts.  
- Allows the user to continue playing or exit the program

**New Concepts**  
- for loops.  
- while loops.  
- do-while loops.  
- break and continue statements.  
- Nested loops.  

**Console Output**  
----
## Leveling Up

![Leveling Up](Assets/MathTutorV3_LevelingUp.png)   

[Back to Top](#silly-simple-math-tutor)


----
## Leveling Down

![Leveling Down](Assets/MathTutorV3_LevelingDown.png)   

[Back to Top](#silly-simple-math-tutor)


----
## Invalid Numeric Input

![Invalid Numeric Input](Assets/MathTutorV3_InvalidNumericInput.png)   

[Back to Top](#silly-simple-math-tutor)


----
## Invalid Yes or No Input

![Invalid Yes or No Input](Assets/MathTutorV3_InvalidYesOrNoInput.png)   

[Back to Top](#silly-simple-math-tutor)



## Version 4  
**Maintainers**  
[@stevenbenders](https://github.com/Stbend01) Steven Benders  
[@carmelaegbuonu](https://github.com/carmelaegbuonu) Carmela Egbuonu  

**New Features**  
- Added a 1D vector and a 2D vector.  
- Used Set width for proper alignment.  
- Created a summary report to display levels,

**New Concepts**  
- 1D Vectors
- 2D Vectors
- set width
- Right and Left alignment
- push_back() and size()  

**Console Output**  
---
## Summary Report  
![Summary Report](Assets/MathTutorV4_SummaryReport.png)  

## Version 5  
**Maintainers**  
[@amvins](https://github.com/amvins) Amber Vinsonhaler  
[@carmelaegbuonu](https://github.com/carmelaegbuonu) Carmela Egbuonu  

**New Features**  
- Divided the program into smaller, single-purpose functions.  
- Simplified the main() function by using function calls.  
- Created a header file to store function prototypes.  
- Created a separate source file to store all functions (other than main)  

**New Concepts**  
- Function prototypes.  
- Function definitions and calls.  
- Parameters and arguments.  
- Return types and return values.  
- Void functions.  
- Pass by value and pass by reference.  
- Local and global variables.  
- Header files (.h).  
- Source files (.cpp).  

**Function**  

| Function | What it does |  
| --- | --- |  
| `DisplayGameIntro()` | Prints the welcome banner and some silly math jokes. |  
| `GetUserName()` | Asks for the user's name (spaces allowed), greets them and returns the name. |  
| `GeneratesRandomQuestion(mathLevel)` | Makes a random +,-,*, division question sized to the current level. It avoids negative answers and fractions |  
| `GetNumericValue()` | Keeps prompting until the user types a valid answer then returns it |  
| `GiveThreeAttempts(username, currentQuestion)` | Gives the user up to 3 tries  at a question. It saves the attempt number to the vector or 0 for no succesful attempts |  
| `CheckForLevelChange(totalCorrect,totalIncorect,mathLevel)` | Moves the user up a level after 3 correct answers, or down after 3 wrong ones (never below 1) |  
| `AskToPlayAgain(userName)` | Asks whether to keep playing and accepts only y,yes,n, or no in any capitalization. It returns the answer in lowercase |  
| `DisplaySummaryReport(allQuestions)` | Prints a table of every question with its level and attempts, followed by the totals and the percent correct |  

[Back to Top](#silly-simple-math-tutor)

## Version 6
**Maintainers**

[@deanyoung12](https://github.com/deanyoung12)Dean Young   
[@carmelaegbuonu](https://github.com/carmelaegbuonu) Carmela Egbuonu

**New Features**
- Allows users to save their current game progress to a file.
- Allows users to load a previously saved game when starting the program.
- Asks the user whether they want to save or load a game.
- Displays the number of questions successfully saved or loaded.
- Handles file errors using exceptions.
- Handles invalid math operations using exceptions.

**New Concepts**
- File output using `ofstream`.
- File input using `ifstream`.
- Opening and closing files.
- Reading from and writing to text files.
- Using a global constant for the file name.
- Generalizing functions using parameters.
- Exception handling using `try`, `catch`, and `throw`.
- Using `runtime_error` to report errors.
- Reading and writing data stored in 2D vectors.

**Functions**

| Function | What it does |
| --- | --- |
| `YesNoQuestion(question)` | Asks a yes-or-no question and accepts y, yes, n, or no in any capitalization. Returns the answer in lowercase. |
| `SaveCurrentGame(allQuestions)` | Asks whether the user wants to save their game, then writes the questions stored in the 2D vector to `mathtutor.txt`. |
| `LoadPreviousGame(allQuestions)` | Checks whether a previous game file exists, asks whether the user wants to load it, and reads the saved questions into the 2D vector. |

**Console Output**

---

## Saving Current Game

![Saving Current Game](Assets/MathTutorV6_SaveCurrentGame.png)

[Back to Top](#silly-simple-math-tutor)

---

## Loading Previous Game

![Loading Previous Game](Assets/MathTutorV6_ReloadPreviousGame.png)



[Back to Top](#silly-simple-math-tutor)





