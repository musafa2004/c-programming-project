# C programming project

My first-semester programming project at Universiti Teknologi Malaysia (SECP1103 C Programming Technique, Jan 2023), written in a group of three. Two small programs that read data from files, process it and write reports.

| Program | What it does |
|---|---|
| [Nutrition calculator](nutrition-calculator/) | Reads ten cereals' carbohydrate, protein and fat (in ounces) from `input.dat`, converts them to grams, works out each nutrient's % Daily Value and rates it low, moderate or high. The user can list the cereals at any nutrient and level, and a table is written to `output.txt`. |
| [Exam grader](exam-grader/) | Grades a 20-question multiple-choice exam. The user enters a student ID, sees the missed questions with the correct answers, and gets a percentage and grade. Every student's result is written to `output.txt`. |

The code in the first commit is kept exactly as submitted. The student names, IDs and answers in the data files are sample data.

## Build and run

```
cd nutrition-calculator
gcc q1.c -o q1
./q1
```

```
cd exam-grader
gcc q2.c -o q2
./q2          # try a student ID from StudentsAnswers.dat, e.g. A22EE4012
```

## Known issues in the submitted version

**Nutrition calculator (`q1.c`)**
- Fat %DV is calculated against 50 g, but the daily value for fat is 65 g, so every fat value and fat category is too high.
- The level boundaries are off at the edges: in the report a value of exactly 5% is labelled high instead of low, and in the on-screen list a value of exactly 20% appears under no level. The rule is: 5% or less is low, above 5% and below 20% is moderate, 20% or more is high.
- The averages always divide by 10, whatever the number of cereals in the file.
- The report says "The four cereal type" although there are ten.
- `scanf("%s", &sentinel)` reads a string into a single `char`, which writes past it.

**Exam grader (`q2.c`)**
- The number of students (15) is hard-coded in two loops instead of using the number of lines read.
- `StudentsAnswers.dat` is opened three times but closed only once.
