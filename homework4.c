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
int digitsSum(char input_text[]) {
    int total=0;
    for (int i = 0; input_text[i]!='\0'; i++) {
        if (input_text[i] >= '0' && input_text[i] <= '9') {
            total+=((int)(input_text[i]-'0'));
        }else
            return -1;
    }
    if (total>=10) {
        int digitCountTotal = total;
        char digitCountArray[9999];
        int countArrayIndex=0;
        while (digitCountTotal>0) {
            digitCountArray[countArrayIndex]=(char)('0'+(digitCountTotal%10));
            digitCountTotal/=10;
            countArrayIndex++;

        }

        return digitsSum(digitCountArray);
    }else
        return total;
}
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

    double n1_calc;
    printf("Enter first number: ");
    if (scanf("%lf",&n1_calc)==1) {

    }else {
        printf("Invalid input. Please enter a valid real number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    char operator_calc;
    printf("Enter an operator (+, -, *, /): ");
    scanf("%c",&operator_calc);
    clearInputBuffer();

    double n2_calc;
    printf("Enter second number: ");
    if (scanf("%lf",&n2_calc)==1) {}else {
        printf("Invalid input. Please enter a valid real number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    double result;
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
            return;
        }else
            result = n1_calc/n2_calc;
    }else {
        printf("Error: Invalid operator '%c'. Supported operators are +, -, *, /.\n",operator_calc);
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
    int input=0;
    printf("Enter a non-negative index (0-93): ");
    scanf("%d",&input);
    clearInputBuffer();
    if (!(0<=input&&input<=93)) {
        printf("Error: Index must be between 0 and 93 inclusive.\n");
        return;
    }

    int count=2;
    int posZero = 0;
    int posOne = 1;
    unsigned long long lastNum=0;
    unsigned long long recentNum=1;
    unsigned long long fibSum;

    while (count<=input) {
        if (input==0) {
            fibSum = 0;
            count=input;
            break;
        }
        if (input==1) {
            fibSum = 1;
            count=input;
            break;
        }

        unsigned long long temp = recentNum;
        recentNum = temp+lastNum;
        lastNum = temp;
        printf("total on step %d is: %d\n",count,recentNum);
        if (count==input) {
            fibSum=recentNum;
            break;
        }
        count++;
    }
    printf("F(%d) = %llu\n",input,fibSum);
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
void checkIdDigit(void) {
    int input_length = ID_DIGITS_COUNT+1;

    int input_digits[input_length];
    char temp_char[99999];

    printf("Enter the first %d digits of the ID: ",ID_DIGITS_COUNT);

    /* HINT: "%s" has no width limit - what if the input is longer than the array? */
    if (scanf("%s",temp_char)==1){}else {
        /* HINT: compare this message to example-outputs.pdf character by character (end of the line).
         * Also: scanf("%s") succeeds for "1234abcd" - so where do you actually reject letters? */
        printf("Error: Input must contain only decimal digits (0-9)\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    for (int i = 0; i<=(ID_DIGITS_COUNT); i++) {
        if (i<(ID_DIGITS_COUNT)) {
            if (temp_char[i]=='\0') {
                /* HINT: the "8" here is a magic number - which #define should it be? (%d) */
                printf("Error: Input must consist of exactly 8 digits.\n");
                return;
            }
            /* HINT: this converts the character to its number - but what if it's 'a'?
             * Is there a check that temp_char[i] is between '0' and '9'? */
            input_digits[i] = (((int) temp_char[i])-'0');
        }else {
            if (temp_char[i]!='\0') {
                printf("Error: Input must consist of exactly 8 digits.\n");
                return;
            }
        }
    }

    /* HINT: what does this loop do to the values you just converted above?
     * Print input_digits[0] after it - is it 1 or 49? Do you need this loop at all? */
    for (int i = 0; temp_char[i]!='\0'; i++) {
        input_digits[i]=temp_char[i];
    }

    int sum = 0;
    for (int i = 0; temp_char[i]!='\0'; i++) {
        int digit = input_digits[i];

        /* HINT: the PDF says positions 2, 4, 6, 8 counting from 1.
         * Which array indexes are those? Does i%2==0 pick them? */
        if ((i%2)==0) {
            /* HINT: 0 * anything = ? And the PDF says multiply by 2 - not by the earlier digits.
             * Do you need the inner j loop? */
            int even_sum = 0;
            for (int j = 0; j<=i;j++) {
                even_sum*=input_digits[j];
            }
            /* HINT: debug print - any extra output breaks the exact-match requirement. */
            printf("even_sum_%d (value: %d): %d\n",i,digit,even_sum);
            /* HINT: what is added to sum when the doubled value is less than 10? */
            if (even_sum>=10) {
                while (even_sum>0) {
                    /* HINT: & is bitwise AND. Which operator gives the last digit? */
                    sum+= even_sum%10;
                    even_sum/=10;
                }
            }
        }else
            sum+=digit;
    }
    /* HINT: debug print - remove before submitting. For 12345678 this should be 38. */
    printf("Sum: %d\n",sum);
    int check_digit = (10 - (sum % 10)) % 10;

    printf("Check digit: %d\n",check_digit);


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
        printf("Error: Number must be non-negative.\n");
        return;
    }
    total= digitsSum(input_text);

    if (total=-1) {
        printf("Input must contain only decimal digits (0-9).");
        return;
    }
    printf("Final digit sum: %d\n",total);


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
