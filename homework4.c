#include <stdio.h>
#include <string.h>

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
#define SEVEN_BOOM_MARKER         (SEVEN_BOOM_LIMIT + 1)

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

int digitsSum(char inputText[]) {
    int total=0;
    for (int i = 0; inputText[i]!='\0'; i++) {
        if (inputText[i] < '0' || inputText[i] > '9') {
            return -1;
        }
        total+=((int)(inputText[i]-'0'));
    }
    if (total<10) {
        return total;
    }

    int digitCountTotal = total;
    char digitCountArray[INPUT_SIZE];
    int countArrayIndex=0;
    while (digitCountTotal>0) {
        digitCountArray[countArrayIndex]=(char)('0'+(digitCountTotal%10));
        digitCountTotal/=10;
        countArrayIndex++;
    }
    digitCountArray[countArrayIndex]='\0';

    return digitsSum(digitCountArray);
}

int isAllDigits(char text[]) {
    for (int i = 0; text[i] != '\0'; i++) {
        if (!(text[i] >= '0' && text[i] <= '9')) {
            return -1;
        }
    }
    return 0;
}

int sevenBoomChecker(int num) {
    int firstNum = num;
    if (num%7==0) {
        return SEVEN_BOOM_MARKER;
    }

    while (num>0) {
        if (num%10==7) {
            return SEVEN_BOOM_MARKER;
        }
        num/=10;
    }

    return firstNum;
}
// you may add more helpers...

int main(void) {
    int choice = 0;
    do {
        printMenu();
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");

            /* Clear the invalid input so the next scanf can read. */
            int character;
            while ((character = getchar()) != '\n' && character != EOF) {
                /* Discard remaining characters on this line. */
            }

            choice = 0;
            continue;
        }

        switch (choice) {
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
void printMenu(void) {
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
static void clearInputBuffer(void) {
    int character;
    while ((character = getchar()) != '\n' && character != EOF) {
        /* Discard remaining characters on this line. */
    }
}

/*
 * Exercise 1: Calculator
 * Ask for two numbers and an operator (+, -, *, /), then print the result.
 */
void runCalculator(void) {
    /* TODO: Implement the calculator. */

    double firstNumber;
    printf("Enter first number: ");
    if (scanf("%lf",&firstNumber)!=1) {
        printf("Invalid input. Please enter a valid real number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    char operatorSymbol;
    printf("Enter an operator (+, -, *, /): ");
    if (scanf("%c",&operatorSymbol)!=1) {
        printf("Invalid input. Please enter a valid operator.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    double secondNumber;
    printf("Enter second number: ");
    if (scanf("%lf",&secondNumber)!=1) {
        printf("Invalid input. Please enter a valid real number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (operatorSymbol == '/' && secondNumber==0) {
        printf("Error: Division by zero is not allowed.\n");
        return;
    }

    double result;

    switch (operatorSymbol) {
        case '+':
            result=firstNumber+secondNumber;
            break;
        case '-':
            result=firstNumber-secondNumber;
            break;
        case '*':
            result=firstNumber*secondNumber;
            break;
        case '/':
            result=firstNumber/secondNumber;
            break;
        default:
            printf("Error: Invalid operator '%c'. Supported operators are +, -, *, /.\n",operatorSymbol);
            return;
    }

    printf("Result: %.2f\n",result);
}

/*
 * Exercise 2: Fibonacci
 * Ask for a non-negative index and print the Fibonacci number at that index.
 * The sequence starts with F(0) = 0 and F(1) = 1.
 */
void printFibonacci(void) {
    /* TODO: Implement Fibonacci. */
    int input=0;
    printf("Enter a non-negative index (0-93): ");
    if (scanf("%d",&input)!=1) {
        printf("Invalid input. Please enter an integer.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();
    if (!(0<=input&&input<=FIBONACCI_MAX_INDEX)) {
        printf("Error: Index must be between 0 and 93 inclusive.\n");
        return;
    }

    int count=2;
    unsigned long long lastNum=0;
    unsigned long long recentNum=1;
    unsigned long long fibSum=(unsigned long long)input;

    while (count<=input) {
        unsigned long long temp = recentNum;
        recentNum = temp+lastNum;
        lastNum = temp;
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
void printMultiplicationTable(void) {
    /* TODO: Implement the multiplication table. */
    printf("    |");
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
    /* TODO: Implement the ID check digit calculation. */
    char idText[(INPUT_SIZE+1)];

    printf("Enter the first %d digits of the ID: ",ID_DIGITS_COUNT);
    scanf("%255s",idText);
    clearInputBuffer();
    if (isAllDigits(idText)!=0) {
        printf("Error: Input must contain only decimal digits (0-9).\n");
        return;
    }
    if ((int)strlen(idText)!=ID_DIGITS_COUNT) {
        printf("Error: Input must consist of exactly %d digits.\n",ID_DIGITS_COUNT);
        return;
    }

    int sum = 0;
    for (int i = 0; i<ID_DIGITS_COUNT; i++) {
        int digit = idText[i]-'0';
        if ((i%2)!=0) {
            /* if the doubled digit has 2 digits, this adds them up (14 -> 1+4).
               if it has 1 digit, digit/10 is 0, so it stays the same */
            digit = digit*2;
            digit = (digit/10)+(digit%10);
        }
        sum+=digit;
    }
    int checkDigit = (10 - (sum % 10)) % 10;

    printf("Check digit: %d\n",checkDigit);
}

/*
 * Exercise 5: Final digit sum
 * Repeatedly sum the digits until only one digit remains.
 */
void calculateDigitsSum(void) {
    /* TODO: Implement the final digit sum. */
    char inputText[INPUT_SIZE];
    printf("Enter a non-negative integer: ");
    scanf("%255s",inputText);
    clearInputBuffer();

    if (inputText[0] == '-') {
        printf("Error: Number must be non-negative.\n");
        return;
    }
    int total = digitsSum(inputText);

    if (total==(-1)) {
        printf("Invalid input. Please enter a valid non-negative integer.\n");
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
void processNumbersList(void) {
    /* TODO: Implement the numbers list. */
    long long sum=0;
    double acceptedCount=0;
    long long largestNum=0;
    long long input;
    int hasValidNum = 0;

    printf("Enter positive integers (enter 0 or a negative number to stop):\n");

    do {
        if (scanf("%lld",&input)!=1) {
            printf("Invalid input. Please enter integers only.\n");
            clearInputBuffer();
            return;
        }

        if (input%5==0) {
            continue;
        }
        if (input<=0) {
            continue;
        }

        if (hasValidNum==0) {
            hasValidNum = 1;
        }

        if (input>largestNum) {
            largestNum=input;
        }

        sum+=input;

        acceptedCount++;

    } while (input>0);
    clearInputBuffer();

    if (hasValidNum==0) {
        printf("No valid numbers were accepted. Sum, average, and maximum are unavailable.\n");
        return;
    }

    double avgValue=(double) sum/ acceptedCount;
    printf("Sum: %lld\nAverage: %.2f\nLargest: %lld\n",sum,avgValue,largestNum);
}

/*
 * Exercise 7: Seven Boom
 * Play from 1 through SEVEN_BOOM_LIMIT.
 * Replace numbers that are multiples of 7 or contain the digit 7 with "b".
 * The player loses after an invalid answer and wins by reaching the limit.
 */
void playSevenBoom(void) {
    /* TODO: Implement Seven Boom. */
    int count = 1;
    int isUserTurn = 1;
    int didUserDoBoom = 0;
    printf("Starting Seven Boom from 1 to %d!\n", SEVEN_BOOM_LIMIT);
    while (count<=SEVEN_BOOM_LIMIT) {
        int input;
        if (isUserTurn) {
            input = 0;
            didUserDoBoom = 0;
            char tempChar=' ';
            printf("Your turn: ");
            if (scanf("%d",&input)!=1) {
                scanf("%c",&tempChar);
                if (tempChar=='b'||tempChar=='B') {
                    didUserDoBoom=1;
                } else {
                    input = 0;
                }
            }

            int expectedNum=sevenBoomChecker(count);

            if (expectedNum==SEVEN_BOOM_MARKER) {
                if (didUserDoBoom==0) {
                    printf("Wrong! Expected 'b'. You lose. haha!\n");
                    return;
                }
            } else {
                if (didUserDoBoom==1||input!=count) {
                    printf("Wrong! Expected %d. You lose. haha!\n",count);
                    return;
                }
            }

            count++;
            isUserTurn=0;
            clearInputBuffer();
            continue;
        }
        int expectedNum = sevenBoomChecker(count);
        if (expectedNum ==SEVEN_BOOM_MARKER) {
            printf("Computer: b\n");
        } else {
            printf("Computer: %d\n",expectedNum);
        }

        isUserTurn=1;
        count++;
    }

    printf("Congratulations! You reached %d and won Seven Boom! You are worthy of my special method!\n", SEVEN_BOOM_LIMIT);
}
