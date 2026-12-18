# Function Tabulator

A C++ console application that tabulates a piecewise-defined function over the interval [a, b] with a step size of h using Formula.
The project includes source code, UML and Use Case diagrams, a flowchart, usage scenarios, and reports for laboratory assignments 1-5.

## Author
- Student: Sokurenko David
- University: National Technical University «Kharkiv Polytechnic Institute»
- Group: KN-226e
- Year: 2026

## Formula

```math
y =
\begin{cases}
12x - \displaystyle\sum_{i=2}^{n+1}(i - x^2), & x < 0, \\
\displaystyle\sum_{i=0}^{n}\prod_{j=1}^{n-1} \frac{i+j}{x^2} - 5x, & x \geq 0.
\end{cases}
```

## Input data
| Parameter | Description | Requirement |
|----------|------|--------|
| a | Starting value of x | Number, -1000 ≤ a ≤ 1000 |
| b | End value of x | Number, b ≥ a, -1000 ≤ b ≤ 1000 |
| h | Step size | Number, h > 0, gives at most 1000 results |
| n | Loops limit | Integer, 2 ≤ n ≤ 1000 |

The value x = 0 is not calculated (division by zero); an error message is written to the results file for it.

## Main Menu
1. Input data (from keyboard or file)
2. Calculate result
3. Exit

When entering data via the keyboard, the letter `q` cancels the input and returns you to the main menu.

## Input from file
The file must be located in the same folder as the program and contain 4 numbers, each on a new line: a, b, h, n. Example: [input.txt](input.txt).

## Results
Every step of the range is shown in the table in the console (at most 1000 steps). All results are automatically saved to a file `results.txt`.
## Example of program work

### Keyboard input
![Keyboard input](docs/screenshots/keyboard_input.png)

### File input
![File input](docs/screenshots/file_input.png)

## Diagrams and Modeling

### Lab №1
**Use Case Diagram**

![Use case diagram](docs/use_case_diagram.png)

**Activity Diagram**

![Activity diagram](docs/activity_diagram.png)

### Lab №2
**Flowchart (screen transition diagram)**

![Flowchart](docs/flowchart.png)

**Use cases:** [docs/use_case_scenarios.md](docs/use_case_scenarios.md)

## Reports
- [Lab. №1](docs/reports/Report_Sokurenko_226e_Lab1.docx)
- [Lab. №2](docs/reports/Report_Sokurenko_226e_Lab2.docx)
- [Lab. №3](docs/reports/Report_Sokurenko_226e_Lab3.docx)
- [Lab. №4](docs/reports/Report_Sokurenko_226e_Lab4.docx)
- [Lab. №5](docs/reports/Report_Sokurenko_226e_Lab5.docx)
  
- [SRS (Wiki)](https://github.com/wwaterloo/function-tabulator/wiki)

## Assembly and startup
The program uses `Windows.h`, so it runs on Windows (Visual Studio or MinGW):
```
g++ src/code.cpp -o tabulator.exe
tabulator.exe
```

## Technologies and Tools
C++ (Visual Studio), Visual Paradigm
