# Coding Style Guide — C

**Bar-Ilan University · Introduction to Computer Science**

> **For AI assistants:** Treat this file as binding instructions when you write, review or refactor code for this course. Rules use **MUST**, **MUST NOT** and **SHOULD**. Each rule has an ID (for example `C-1.3`) so you can cite it in reviews. Section 0 is the short version. The sections after it give the full rules with examples.

---

## 0. Quick Reference (Rule Summary)

### C: hard requirements
- **MUST** compile on the university servers (`u2` / `planet`) with **zero errors and zero warnings** using `gcc *.c -std=c99` (add `-lm` if `math.h` is allowed).
- **MUST** start every submitted `.c` / `.h` file with the file header comment block (Name, ID, Assignment).
- **MUST** put a function header comment block before every function.
- **MUST** write all comments in English.
- **MUST NOT** use magic numbers, Hebrew words in English letters, or global/static variables unless there is a documented reason.

### Naming
| Element | Style | Example |
|---|---|---|
| Variables | `mixedCase` | `playerHeight`, `firstName` |
| Functions | `mixedCase`, verb-based | `setTime`, `getInputString` |
| Booleans (vars & functions) | `mixedCase`, question prefix | `isEmpty`, `hasLicence`, `canEvaluate` |
| Constants (`#define` / `const`) | `UPPER_CASE` | `DAYS_IN_WEEK`, `PI` |
| `enum` type | `CamelCase` | `Day` |
| `enum` values | `UPPER_CASE` | `SUNDAY`, `MONDAY` |
| `struct` type | `CamelCase` | `Person` |
| `struct` fields | `mixedCase` | `numOfKids` |
| Short-lived loop/temp vars | short names allowed | `i`, `j`, `k`, `x`, `y` |

### Formatting
- One statement per line.
- Indent with **one tab** (or 4 spaces if your editor inserts spaces). **Never mix tabs and spaces** in one file.
- Lines are at most **120 characters**.
- At most 1–2 blank lines between code sections.
- Pick **one brace style** (Allman or K&R) and use it in every file of an assignment.

### Control flow
- Keep nesting shallow; rewrite conditions so the code stays near the left margin.
- Every `switch` has a `default` (unless it truly cannot be reached).
- No `else` after an `if` block that ends in `return`.
- `for` counters change **only** in the loop's third clause.
- `while` counters change **only** at the start or the end of the loop body.

---

## Introduction

Most of a programmer's time goes into **maintaining existing code**: upgrading it and fixing bugs. Writing new code takes less. Most modern code is built on top of existing code, and every language comes with a library of ready-made functions. Code that is not written simply, and that has no comments or explanations, will be very hard to fix, upgrade or maintain later.

This document sets out the style required for C code in this course. In general, your code must be:

1. **Correct and robust.** Free of bugs and resilient to user mistakes.
2. **Easy to use and understand.**
3. **Simple to maintain.**

This guide is a **minimum**. If you want to build good habits early (habits are hard to change later), see <http://geosoft.no/development/cppstyle.html>.

---

## Naming Style Definitions

| Term | Definition | Example |
|---|---|---|
| **CamelCase** (also CapWords, CapitalizedWords) | No spaces; every word starts with a capital letter. | `StudentRecord` |
| **mixedCase** | No spaces; the first word is all lowercase and each later word starts with a capital. A single word is all lowercase. | `studentRecord`, `count` |
| **UPPER_CASE** | Capital letters only; words separated by underscores. | `MAX_STUDENTS` |

---

## Compilation Requirements

| ID | Rule |
|---|---|
| C-0.1 | Code **MUST** compile on the university servers (`u2` / `planet`) with **no errors and no warnings**. |
| C-0.2 | Unless the assignment says otherwise, compile with: `gcc *.c -std=c99` |
| C-0.3 | If `math.h` is allowed, add the `-lm` flag so the linker links the math library: `gcc *.c -std=c99 -lm` |

---

## 1. Names

| ID | Rule |
|---|---|
| C-1.1 | An identifier's name **MUST** be informative and describe what it holds or does. |
| C-1.2 | **MUST NOT** use Hebrew words written in English letters (for example `shemPrati`, `kabelKelet`). |
| C-1.3 | Variable names **MUST** be short, meaningful and `mixedCase` (`playerHeight`, `firstName`). Short-lived variables **MAY** have short names (`x`, `y`, `i`, `j`, `k`). Long-lived variables **MUST NOT**. |
| C-1.4 | Function names **SHOULD** describe the action the function performs, in `mixedCase` (`setTime`, `getInputString`). |
| C-1.5 | Boolean variables and boolean functions **SHOULD** start with `is` (`isEmpty`, `isValid`), so they read like a yes/no question. Another verb is fine if it fits better, as long as the name is still a question (`hasLicence`, `canEvaluate`, `shouldSort`). |
| C-1.6 | Constants defined with `#define` or `const` **MUST** be `UPPER_CASE` (`DAYS_IN_WEEK`, `PI`, `COLOR_BLUE`). |
| C-1.7 | `enum`: the type name is `CamelCase`, the values are `UPPER_CASE`, and variables of that type are `mixedCase`. |
| C-1.8 | `struct`: the type name is `CamelCase` and its fields are `mixedCase`. |
| C-1.9 | File names are covered by the rules below. |

**C-1.7 example (`enum`):**
```c
enum Day { SUNDAY, MONDAY };
enum Day today;
```

**C-1.8 example (`struct`):**
```c
struct Person {
	char* name;
	int id;
	int numOfKids;
};
```

**C-1.9 file names:**
- A file name **MUST** describe its content or role, unless the assignment gives the exact name to submit.
- Header files use the `.h` extension.
- Source files use the `.c` extension.
- Makefiles are named exactly `makefile`, with no extension.

---

## 2. Variables, Operators and Expressions

| ID | Rule |
|---|---|
| C-2.1 | Avoid global and static variables as much as possible. If you use one (there must be a good reason), you **MUST** add a comment explaining why it was necessary. |
| C-2.2 | Initialize variables with a sensible value at the point where you declare them. If that is not possible, or it would make the code much harder to read, keep the time a variable stays uninitialized as short as possible. |
| C-2.3 | Let the compiler compute sizes of types and structs. Use `sizeof`, never a hard-coded size. When you define a constant array, compute its length with `sizeof` and define a separate constant for it right after. |
| C-2.4 | Prefer **explicit casting** over relying on the compiler's implicit conversions. |
| C-2.5 | To check whether a pointer is valid, compare it to `NULL`, not to `0`. |
| C-2.6 | **No magic numbers.** Every number in the code must be tied to the program's logic, which usually means a named constant. When you use a character as text, write the character literal in quotes (`'A'`), not its ASCII value (`65`). |

**Examples:**
```c
// C-2.3: array length derived with sizeof
const int PRIMES[] = { 2, 3, 5, 7, 11 };
#define PRIMES_LEN (sizeof(PRIMES) / sizeof(PRIMES[0]))

// C-2.4: explicit cast
double average = (double)sum / count;

// C-2.5: compare pointers to NULL
if (ptr == NULL) {
	return;
}

// C-2.6: named constants and char literals, not magic numbers
#define PASSING_GRADE 60
if (grade >= PASSING_GRADE && letter != 'F') { ... }
```

---

## 3. Statements and Control Flow

| ID | Rule |
|---|---|
| C-3.1 | Avoid nested code (an `if` inside an `if`, and so on) as much as possible. Rework the conditions and logic so the code stays near the left side of the screen. |
| C-3.2 | Every `switch` **MUST** have a `default` case, unless that case can never be reached. |
| C-3.3 | When an `if` block ends in `return`, do not write an `else` block after it. |
| C-3.4 | In a `for` loop, **MUST NOT** change the loop counter inside the body. Change it only in the third clause of the header (`C` in `for (A; B; C)`). |
| C-3.5 | In a counter-driven `while` loop, change the counter **only** at the start or the end of the loop body. |

**C-3.1 / C-3.3 example (early return instead of nesting):**
```c
// Avoid
if (input != NULL) {
	if (isValid(input)) {
		process(input);
	}
}

// Prefer
if (input == NULL) {
	return;
}
if (!isValid(input)) {
	return;
}
process(input);
```

---

## 4. Comments

| ID | Rule |
|---|---|
| C-4.1 | All comments **MUST** be in **English**. |
| C-4.2 | Every submitted file (headers and sources) **MUST** begin with a file header comment block in the format below. The number of asterisks does not matter, but they should frame the comment neatly. |
| C-4.3 | Comments describe code segments in words (in English): the algorithm used and anything not obvious at a glance. There is no exact rule for how many comments to write. A good rule of thumb: explain the code to someone who knows C but has not seen the assignment. |
| C-4.4 | Use block comments and line comments as described below. |
| C-4.5 | Every function **MUST** have a function header comment block in the format below. |

### C-4.2 File header

**Template:**
```c
/***********************
* Name
* ID
* Assignment
***********************/
```

**Example:**
```c
/***********
* Israel Israeli
* 123456789
* ass01
***********/
```

### C-4.4 Block and line comments

```c
/* This is a block comment about the while loop */
while (condition) {
	// This is a line comment about the counter
	int counter;

	/* This is a block comment about the if condition */
	if (condition) {
		...
	}
}
```

- **All** comments go **before** the code they describe, indented to match that code.
- Put a **blank line before every block comment**.
- A **line comment** is short and describes simple variables or short code segments.
- A line comment **MUST** sit on the line **above** the code it refers to, never at the end of the code line.
- **MUST NOT** spread a line comment over several lines. If you need more than one line, use a block comment.

### C-4.5 Function header

The comment should summarize the function: anyone who reads it should know what the function does and how to call it without reading its code. The number of asterisks does not matter.

| Field | Meaning |
|---|---|
| **Function Name** | The function's name. |
| **Input** | The **parameters** (not input from the user). |
| **Output** | The **return value** (not what the function prints). |
| **Function Operation** | A general description of what the function does. User input and screen output can be described here. |

**Template:**
```c
/******************
* Function Name:
* Input:
* Output:
* Function Operation:
******************/
```

**Example:**
```c
/***********************************************************************************
* Function Name: convertGradeToCharacter
* Input: int grade (valid values: 0 <= grade <= 100)
* Output: char (values between 'A'-'D', 'F' and 'E')
* Function Operation: the function converts the given grade into a character:
*                     100-90 => 'A', 89-80 => 'B', 79-70 => 'C', 69-60 => 'D',
*                     otherwise 'F' (Fail).
*                     If the grade is invalid, the function prints an error message
*                     and returns 'E' (Error).
***********************************************************************************/
char convertGradeToCharacter(int grade) {
	// the code...
}
```

---

## 5. Readability

| ID | Rule |
|---|---|
| C-5.1 | **One statement per line.** Do not put two statements separated by `;` on the same line. |
| C-5.2 | One indentation level is **one tab**. If your editor inserts spaces, set the indent width to **4 spaces**. **MUST NOT** mix tabs and spaces in the same file. |
| C-5.3 | Don't leave too many blank lines. One or two between code sections is fine and helps reading. |
| C-5.4 | Lines **MUST NOT** exceed **120 characters**. Many editors can show a vertical ruler at that column. |
| C-5.5 | When you split one statement across two lines, the **operator or comma goes at the end** of the first line, and the second line is indented to line up with the start of the expression that was split. |
| C-5.6 | For opening blocks (functions, loops, conditions, structs and so on) choose **one** of the two styles below and use it **consistently in every file** of an assignment. The left (Allman) style makes files longer. |

**C-5.5 examples (line wrapping):**
```c
a = (b + c) *
    (c + d);

if ((a == b) &&
    (c == d)) {
	...
}

printf("%d %s\n",
       (a + b),
       "abcd");
```

**C-5.6 brace styles:**

| Allman (brace on its own line) | K&R (brace on the same line) |
|---|---|
| <pre>int max(int arg1, int arg2)<br>{<br>    // code...<br>}<br><br>if (condition)<br>{<br>    // code...<br>}</pre> | <pre>int max(int arg1, int arg2) {<br>    // code...<br>}<br><br>if (condition) {<br>    // code...<br>}</pre> |

**Style chosen: K&R** (brace on the same line). Always use K&R, in every file.

---

## Appendix: AI Review Checklist

When reviewing or generating code for this course, check every item and cite the rule ID for each violation:

- [ ] Compiles with `gcc *.c -std=c99` (plus `-lm` if `math.h` is used) with no warnings. *(C-0.1–C-0.3)*
- [ ] File header block present in every `.c` / `.h` file. *(C-4.2)*
- [ ] Function header block before every function. *(C-4.5)*
- [ ] All comments in English, placed above the code they describe, never at the end of a line. *(C-4.1, C-4.4)*
- [ ] Naming follows the table in Section 0; no Hebrew words in English letters. *(C-1.x)*
- [ ] No magic numbers; character literals instead of ASCII codes. *(C-2.6)*
- [ ] No unexplained globals or statics. *(C-2.1)*
- [ ] Pointers compared to `NULL`; `sizeof` used for sizes; explicit casts. *(C-2.3–C-2.5)*
- [ ] Shallow nesting, `default` in every `switch`, no `else` after `return`. *(C-3.1–C-3.3)*
- [ ] Loop counters changed only in allowed places. *(C-3.4, C-3.5)*
- [ ] One statement per line, lines of 120 characters or fewer, consistent indentation and brace style. *(C-5.x)*
