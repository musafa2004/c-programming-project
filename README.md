# C programming project

My first-semester programming project at Universiti Teknologi Malaysia (SECP1103 C Programming Technique, Jan 2023), written in a group of three. Two small programs that read data from files, process it and write reports.

| Program | What it does |
|---|---|
| [Nutrition calculator](nutrition-calculator/) | Reads ten cereals' carbohydrate, protein and fat (in ounces) from `input.dat`, converts them to grams, works out each nutrient's % Daily Value and rates it low, moderate or high. The user can list the cereals at any nutrient and level, and a table is written to `output.txt`. |
| [Exam grader](exam-grader/) | Grades a 20-question multiple-choice exam. The user enters a student ID, sees the missed questions with the correct answers, and gets a percentage and grade. Every student's result is written to `output.txt`. |

The first commit keeps the code exactly as submitted. The second commit, *Revisited in 2026*, fixes the bugs listed below. The student names, IDs and answers in the data files are sample data.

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

## Fixed in 2026

The submitted version had these bugs; the second commit fixes them.

**Nutrition calculator (`q1.c`)**
- Fat %DV was calculated against 50 g; the daily value for fat is 65 g. Cereal A's fat now shows 15.7% (moderate), as in the project brief.
- The level boundaries were off at the edges: a value of exactly 5% was labelled high in the report, and exactly 20% appeared under no level in the on-screen list. Now 5% or less is low, above 5% and below 20% is moderate, and 20% or more is high.
- The averages always divided by 10; they now divide by the number of cereals read.
- The report said "The four cereal type"; it now prints the real count.
- `scanf("%s", &sentinel)` read a string into a single `char`; it is now `scanf(" %c", &sentinel)`.

**Exam grader (`q2.c`)**
- The number of students (15) was hard-coded in two loops; both now use the number of lines read from the file.
- `StudentsAnswers.dat` was opened three times but closed once; the unused opens were removed, so every file opened is closed.
