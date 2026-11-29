# CE_Cpp Projects

A collection of C++ projects completed for a Computer Engineering course. The repository contains a library-management exercise, simple console games, and an educational file-recovery example.

## Projects

| Project | Directory | Description |
|---|---|---|
| School Library System | [`School_library/`](./School_library/) | Demonstrates classes, enumerations, vectors, operator overloading, and library transactions such as checking books out and in. |
| Hangman | [`games/hangman.cpp`](./games/hangman.cpp) | A console word-guessing game with random words, guessed-letter tracking, and ASCII art. |
| Tic-Tac-Toe | [`games/tic%20tac%20toe.cpp`](./games/tic%20tac%20toe.cpp) | A two-player 3×3 Tic-Tac-Toe game for the console. |
| File Move/Recovery Example | [`cppMalware/virus.cpp`](./cppMalware/virus.cpp) and [`cppMalware/anti_virus.cpp`](./cppMalware/anti_virus.cpp) | An educational pair of programs that move folder contents to a recovery folder and restore them after confirmation. |

## Requirements

- A C++ compiler supporting C++17
- A terminal or command prompt

Suitable compiler options include:

- G++ on Linux or Windows (MinGW)
- Clang
- Microsoft Visual C++

## How to Compile and Run

Compile a source file from the repository root and run the generated executable.

### Linux/macOS

```bash
g++ -std=c++17 -o school_library School_library/school_libr.cpp
./school_library
```

```bash
g++ -std=c++17 -o hangman games/hangman.cpp
./hangman
```

```bash
g++ -std=c++17 -o tic_tac_toe "games/tic tac toe.cpp"
./tic_tac_toe
```

```bash
g++ -std=c++17 -o move_files cppMalware/virus.cpp
./move_files
```

```bash
g++ -std=c++17 -o recover_files cppMalware/anti_virus.cpp
./recover_files
```

### Windows (G++)

```powershell
g++ -std=c++17 -o school_library.exe School_library\school_libr.cpp
.\school_library.exe
```

```powershell
g++ -std=c++17 -o hangman.exe games\hangman.cpp
.\hangman.exe
```

```powershell
g++ -std=c++17 -o tic_tac_toe.exe "games\tic tac toe.cpp"
.\tic_tac_toe.exe
```

## Usage Notes

### School Library System

The program creates sample books and patrons, then demonstrates:

- Adding books and patrons
- Checking for duplicate ISBNs or library cards
- Checking out and returning books
- Preventing checkout when a patron owes fees
- Recording transactions
- Listing patrons with outstanding fees

### Hangman

The computer randomly chooses a word from a built-in list. Enter one letter at a time. The player has six incorrect guesses before losing.

### Tic-Tac-Toe

Two players take turns entering a number from 1 to 9, corresponding to the board position. The first player to complete a row, column, or diagonal wins.

### File Move and Recovery Example

The `virus.cpp` program moves the contents of a folder to a sibling folder ending in `.recovery_backup`. The `anti_virus.cpp` program moves those items back to the original folder.

> [!WARNING]
> These programs modify files and directories. Use them only in an isolated test folder containing copies or temporary files. Always confirm the selected path before continuing, and never test them on an important directory.

## Repository Structure

```text
CE_Cpp_project/
├── README.md
├── School_library/
│   └── school_libr.cpp
├── cppMalware/
│   ├── virus.cpp
│   └── anti_virus.cpp
└── games/
    ├── hangman.cpp
    └── tic tac toe.cpp
```

## License

This repository does not currently include a license file. Add a license if you plan to distribute or reuse the project publicly.
