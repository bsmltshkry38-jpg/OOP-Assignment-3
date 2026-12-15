# Cairo University - Faculty of Computing and AI

## CS213: Object Oriented Programming
* Assignment #3 / Project (2026 / 2027) 
* **Instructor:** Dr. Mohammad El-Ramly

---

## 📌 Program Description
This project is a standard C++ implementation of a modular Board Game Suite built on top of BoardGame_Framework.h and GameEngine<T>, following Object-Oriented Programming principles without modifying the core framework classes. It supports console gameplay through a unified menu as well as smart AI opponents and graphical/console execution modes.

---

## 👥 Team Members
* Fatma Ahmed (ID: 20250461)
* A'laa Radwan (ID: 20251050)
* Basmala Shoukry (ID: 20251074)
* Shaza Mohsen (ID: 20250321)

---

## 📂 Project Components & Structure
* **BoardGame_Framework.h:** Core abstract classes and game engine (Board<T>, Player<T>, UI<T>, ConsoleUI<T>, GameEngine<T>).
* **main.cpp:** Unified console entry point and game/player selection menu connecting all team games.
* **Individual Games:**
  1. SUS
  2. Four-in-a-row
  3. 5x5 Tic Tac Toe
  4. Word Tic-tac-toe
  5. Misère Tic Tac Toe
  6. Diamond Tic-Tac-Toe
  7. 4x4 Tic-Tac-Toe
  8. Pyramid Tic-Tac-Toe
* **Group Games:**
 
  9. Numerical Tic-Tac-Toe
  10. Memory Tic-Tac-Toe
  11. Infinity Tic-Tac-Toe
* **GUI & Smart AI:**
  Windows GUI implementation (*-Windows.cpp / GUI entry) and smart AI players for individual games.

---

## ⚙️ How to Install & Run
1. Clone or open the private repository/project folder in your C++ environment (such as Visual Studio or VS Code).
2. Ensure required supporting files (such as dic.txt for Word Tic-Tac-Toe) are placed in the working/output directory.
3. For the Console app, compile and run main.cpp along with the framework and game source files (excluding GUI entry files).
4. For the GUI app, build the Windows GUI entry file(s) with the framework and game classes, then follow the on-screen/console prompts to select the game and player types.
