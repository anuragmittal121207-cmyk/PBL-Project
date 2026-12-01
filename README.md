# UniPlan – Simple Desktop Timetable Manager

A beginner-friendly C project with a native Windows desktop GUI.

## What it does

- Loads sample courses, faculty, classrooms and time slots.
- Validates basic input data.
- Generates a timetable using a greedy algorithm.
- Generates a timetable using backtracking.
- Checks these scheduling constraints:
  - A teacher cannot teach two classes in the same slot.
  - A student group cannot attend two classes in the same slot.
  - A room cannot host two classes in the same slot.
  - Room capacity must be large enough for the class.
- Sorts courses by student count using selection sort.

## Requirements

- Windows 10 or Windows 11
- VS Code (optional, but useful)
- MinGW-w64 GCC compiler
- A Windows SDK-compatible `windows.h` header (provided by MinGW-w64)

This uses the native Win32 API. It does not require Python, a browser, or third-party GUI libraries.

## Install the compiler

Install a MinGW-w64 distribution that includes GCC and the Windows headers.
Make sure the folder containing `gcc.exe` is added to the Windows PATH.

Open a NEW terminal and check:

```bat
gcc --version
```

If Windows says `gcc` is not recognized, GCC is not installed correctly or is not on PATH.

## Run using the included batch file

1. Extract the UniPlan folder.
2. Open the folder in VS Code.
3. Open Terminal > New Terminal.
4. Run:

```bat
build.bat
```

The script compiles the project and launches `UniPlan.exe`.

## Compile manually

In the project folder, run:

```bat
gcc -std=c17 -Wall -Wextra -pedantic -mwindows main.c scheduler.c -o UniPlan.exe
```

Then:

```bat
.\UniPlan.exe
```

## How to use the GUI

1. Click **Load Sample Data**.
2. Click **Validate Data**.
3. Click **Generate Greedy** to run the greedy scheduler.
4. Click **Backtracking** to run the recursive backtracking scheduler.
5. Click **Show Timetable** to show the current assignment.
6. Click **View Data** to inspect the sample data.
7. Click **Clear** to clear the output panel.

## Beginner explanation

### Files

- `main.c`: creates the Windows window, buttons and output area. It handles button clicks.
- `scheduler.h`: defines the data structures and declares the C functions.
- `scheduler.c`: contains the sample data, validation, sorting and scheduling algorithms.
- `build.bat`: compiles the C files and launches the app.

### Important C concepts

- `struct`: groups related information, such as a course ID, course name and student count.
- Array: stores multiple courses, rooms or time slots.
- Function: performs one task, such as `load_sample_data()`.
- Header file (`.h`): shares structure definitions and function declarations between C files.
- `#include`: makes declarations from a header available to a source file.
- `schedule[i].assigned`: 1 means the course has been allocated; 0 means it has not.

### Greedy algorithm

The program sorts courses from largest student group to smallest. For each course, it scans time slots and rooms and selects the first combination that satisfies all hard constraints.

Greedy is fast and easy to understand, but it can sometimes fail even when another valid arrangement exists.

### Backtracking algorithm

Backtracking tries a possible room and time slot. It then recursively tries to schedule the next course. If a later course cannot be placed, it undoes the previous choice and tries another one.

Backtracking can take much longer as the number of courses grows.

### Selection sort

The scheduler uses selection sort to arrange course indexes by descending student count. This helps place larger classes first.

## Limitations / next improvements

This is a small educational prototype, not a production university scheduler.

- Sample data is built into the program; there is no form yet for adding records.
- Each course is scheduled once.
- There are no equipment, lecturer availability, lunch-break or multi-hour constraints.
- The GUI is a simple native Windows interface.
- Backtracking is intended for small datasets and can become slow for large ones.
- The current validation checks basic data integrity, not every possible timetable policy.

For a hackathon submission, check your event's AI/originality policy. Use this as a study reference, understand every function, and implement or adapt your final submission according to the rules.
