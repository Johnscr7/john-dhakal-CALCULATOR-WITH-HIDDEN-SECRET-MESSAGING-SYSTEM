# Calculator with Hidden Secret Messaging System

A Qt Widgets application in C++ that works as a normal calculator and hides a password-protected messaging system behind a secret activation sequence.

## Project overview

This application appears to be a normal calculator but contains a concealed messaging feature. Users can perform standard arithmetic operations, while authorized users can unlock a hidden message board by entering a secret trigger sequence and authenticating with a password.

The project demonstrates Qt Widgets, object-oriented programming, GUI development, file handling, and basic access control in C++.

## Features

### Calculator

- Addition
- Subtraction
- Multiplication
- Division
- Calculation history
- Simple and responsive graphical interface

### Hidden secret mode

- Hidden feature activated by pressing the 9 button five consecutive times
- Password setup on first use
- Password verification before access

### Secret messaging system

- Send secret messages
- Reply to existing messages
- Anonymous messaging option
- Timestamp for every message
- Local message storage

### Data storage

- Password stored in an encoded format
- Messages saved locally in a text file

## Technologies used

- Language: C++
- Framework: Qt 6.11.1
- GUI Library: Qt Widgets
- Build System: qmake
- Compiler: MinGW 13.1.0

## Project structure

```
SecretMsgCalc/
├── main.cpp
├── SecretMsgCalc.pro
├── README.md
└── .gitignore
```

For simplicity, the complete implementation is contained in a single main.cpp file.

## Installation

### Prerequisites

- Qt 6.x
- MinGW Compiler
- qmake

### Clone the repository

```bash
git clone https://github.com/Johnscr7/john-dhakal-CALCULATOR-WITH-HIDDEN-SECRET-MESSAGING-SYSTEM.git
```

### Enter the project directory

```bash
cd john-dhakal-CALCULATOR-WITH-HIDDEN-SECRET-MESSAGING-SYSTEM
```

### Build

```bash
qmake SecretMsgCalc.pro
mingw32-make
```

### Run

```bash
.\release\SecretMsgCalc.exe
```

## Hidden feature

To access the secret messaging system:

1. Launch the calculator.
2. Press the 9 button five consecutive times.
3. If this is your first time, create a password.
4. Enter the password.
5. The secret messaging window will open.

## Screenshots

### Calculator

<img width="448" height="603" alt="Calculator window" src="https://github.com/user-attachments/assets/74b370a0-d264-47f2-ab4f-786c1da89a01" />

<img width="447" height="471" alt="Calculator history" src="https://github.com/user-attachments/assets/2cd987c4-e594-4084-90e4-cefaf7c61b2b" />

### Password prompt

<img width="457" height="589" alt="Password prompt" src="https://github.com/user-attachments/assets/848f8f21-e560-49e0-9d16-2252f85d6c5c" />

### Secret messaging window

<img width="608" height="676" alt="Secret messaging window" src="https://github.com/user-attachments/assets/4704df2f-f92d-4198-87d2-bfdc8d557ff4" />

## Generated files

During execution the application automatically creates:

| File | Purpose |
|------|---------|
| password.txt | Stores the encoded password |
| messages.txt | Stores secret messages |

## Concepts demonstrated

- Object-Oriented Programming (OOP)
- GUI Development with Qt Widgets
- Event-driven programming
- File input/output
- Password authentication
- Hidden feature implementation
- Basic data persistence

## Notes

- This project was developed for educational purposes.
- The password encoding method is intended only as a demonstration and should not be considered secure for real-world applications.
- The entire project logic is implemented in a single source file for simplicity.

## Author

John Dhakal

GitHub: https://github.com/Johnscr7

## License

This project is intended for educational and learning purposes.
