#include <stdio.h>

/*
 * Practice 4: Operators and Control Structures
 * Student Name: Ido Fellner
 * Student I.D: 220942775
 * Instructions: Complete the TODO sections in each exercise function.
 */

/* Menu options */
#define MENU_CALCULATOR           1
#define MENU_FIBONACCI            2
#define MENU_MULTIPLICATION_TABLE 3
#define MENU_ID_CHECK             4
#define MENU_DIGITS_SUM           5
#define MENU_NUMBERS_LIST         6
#define MENU_SEVEN_BOOM           7
#define MENU_EXIT                 8

/* Exercise constants */
#define INPUT_SIZE                256
#define FIBONACCI_MAX_INDEX       93
#define ID_DIGITS_COUNT           8
#define MULTIPLICATION_TABLE_SIZE 10
#define SEVEN_BOOM_LIMIT          100

/* Function declarations */
void printMenu(void);
void runCalculator(void);
void printFibonacci(void);
void printMultiplicationTable(void);
void checkIdDigit(void);
void calculateDigitsSum(void);
void processNumbersList(void);
void playSevenBoom(void);

/* Helper declarations */
static void clearInputBuffer(void);
// you may add more helpers...

int main(void)
{
    int choice = 0;
    do
    {
        printMenu();
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Please enter a number.\n");

            /* Clear the invalid input so the next scanf can read. */
            int character;
            while ((character = getchar()) != '\n' && character != EOF)
            {
                /* Discard remaining characters on this line. */
            }

            choice = 0;
            continue;
        }

        switch (choice)
        {
            case MENU_CALCULATOR:
                runCalculator();
                break;

            case MENU_FIBONACCI:
                printFibonacci();
                break;

            case MENU_MULTIPLICATION_TABLE:
                printMultiplicationTable();
                break;

            case MENU_ID_CHECK:
                checkIdDigit();
                break;

            case MENU_DIGITS_SUM:
                calculateDigitsSum();
                break;

            case MENU_NUMBERS_LIST:
                processNumbersList();
                break;

            case MENU_SEVEN_BOOM:
                playSevenBoom();
                break;

            case MENU_EXIT:
                printf("Exiting the program\n");
                break;

            default:
                printf("Invalid choice. Please select an option from the menu.\n");
                break;
        }

        printf("\n");

    } while (choice != MENU_EXIT);

    return 0;
}

/*
 * Prints the available menu options.
 */
void printMenu(void)
{
    printf("========== MENU ==========\n");
    printf("%d. Calculator\n", MENU_CALCULATOR);
    printf("%d. Fibonacci\n", MENU_FIBONACCI);
    printf("%d. Multiplication table\n", MENU_MULTIPLICATION_TABLE);
    printf("%d. ID check\n", MENU_ID_CHECK);
    printf("%d. Digits sum\n", MENU_DIGITS_SUM);
    printf("%d. Numbers list\n", MENU_NUMBERS_LIST);
    printf("%d. Seven Boom\n", MENU_SEVEN_BOOM);
    printf("%d. Exit\n", MENU_EXIT);
    printf("==========================\n");
}

/*
 * Clears remaining characters from stdin up to the next newline or EOF.
 */
static void clearInputBuffer(void)
{
    int character;
    while ((character = getchar()) != '\n' && character != EOF)
    {
        /* Discard remaining characters on this line. */
    }
}

/*
 * Exercise 1: Calculator
 * Ask for two numbers and an operator (+, -, *, /), then print the result.
 */
void runCalculator(void)
{

    float n1_calc;
    printf("Enter first number: ");
    if (scanf("%f",&n1_calc)==1) {

    }else {
        printf("Invalid input. Please enter a valid real number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    char operator_calc;
    printf("Enter an operator (+,-,*,/): ");
    scanf("%c",&operator_calc);
    clearInputBuffer();

    float n2_calc;
    printf("Enter second number: ");
    if (scanf("%f",&n2_calc)==1) {

    }else {
        printf("Invalid input. Please enter a valid real number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    float result;
    /*TODO:make this into switch loop*/

    if (operator_calc == '+') {
        result=n1_calc+n2_calc;
    }else if (operator_calc == '-') {
        result=n1_calc-n2_calc;
    }else if (operator_calc == '*') {
        result=n1_calc*n2_calc;
    }else if (operator_calc == '/') {
        if (n2_calc==0) {
            printf("Error: Division by zero is not allowed.\n");
            clearInputBuffer();
            return;
        }else
            result = n1_calc/n2_calc;
    }else {
        printf("Error: Invalid operator '%c'. Supported operators are +, -, *, /.\n",operator_calc);
        clearInputBuffer();
        return;
    }

    printf("Result: %.2f\n",result);



}

/*
 * Exercise 2: Fibonacci
 * Ask for a non-negative index and print the Fibonacci number at that index.
 * The sequence starts with F(0) = 0 and F(1) = 1.
 */
void printFibonacci(void)
{
    /* TODO: Implement Fibonacci. */
}

/*
 * Exercise 3: Multiplication table
 * Print the multiplication table.
 */
void printMultiplicationTable(void)
{
    printf("\n    |");
    for (int i=1; i<=MULTIPLICATION_TABLE_SIZE; i++) {
        printf("%4d",i);
    }
    printf("\n----+----------------------------------------\n");


    for (int h=1; h<=MULTIPLICATION_TABLE_SIZE;h++) {
        printf("%3d |",h);
        for (int w=1; w<=MULTIPLICATION_TABLE_SIZE; w++) {
            printf("%4d",h*w);
        }
        printf("\n");

    }
}

/*
 * Exercise 4: ID check digit
 * Read the first ID_DIGITS_COUNT digits and calculate the check digit.
 * Every second digit is multiplied by 2; if the result has two digits,
 * add those digits together. Add the resulting digits and calculate
 * the difference to the next multiple of 10.
 */
void checkIdDigit(void)
{
    /* TODO: Implement the ID check digit calculation. */
}

/*
 * Exercise 5: Final digit sum
 * Repeatedly sum the digits until only one digit remains.
 */
void calculateDigitsSum(void)
{

    char input_text[99999];
    printf("Enter a non-negative integer: ");
    scanf("%99998s",input_text);
    clearInputBuffer();

    int total=0;

    if (((int)(input_text[0]-'0')) == -3) {
        printf("Error: number must be non-negative.");
        clearInputBuffer();
        return;
    }
    for (int i = 0; input_text[i]!='\0'; i++) {
        total+=((int)(input_text[i]-'0'));
    }

    printf("%d",total);


}

/*
 * Exercise 6: Numbers list
 * Read positive integers until a non-positive number is entered.
 * Skip multiples of 5. Then print the sum, average, and largest accepted
 * number, as requested in the exercise sheet.
 */
void processNumbersList(void)
{
    /* TODO: Implement the numbers list. */
}

/*
 * Exercise 7: Seven Boom
 * Play from 1 through SEVEN_BOOM_LIMIT.
 * Replace numbers that are multiples of 7 or contain the digit 7 with "b".
 * The player loses after an invalid answer and wins by reaching the limit.
 */
void playSevenBoom(void)
{
    /* TODO: Implement Seven Boom. */
}
