# ✂️ Paper, Stone & Scissor (C++ Console Game)

A console-based **Paper/Stone/Scissor** game built in **C++**. Play against the computer over a configurable number of rounds, complete with round-by-round results, color-coded win/lose/draw feedback, and a final game summary.

---

## ✨ Features

- **🔢 Configurable Rounds:** Choose how many rounds to play (1 to 10) at the start of each game.
- **🤖 Player vs Computer:** Random choice generation for the computer opponent in each round.
- **📊 Round-by-Round Feedback:** Displays choices made by both players and declares the round winner instantly.
- **🎨 Color-Coded Results:** Dynamic console background/text color feedback based on outcomes (Green for Player, Red for Computer, Yellow for Draw), accompanied by an audio beep (`\a`) when the computer wins.
- **🏆 Final Summary Dashboard:** Aggregates total player wins, computer wins, draws, and declares the overall champion after all rounds complete.
- **🔄 Play Again Loop:** Prompts to replay another game match without needing to restart the application.

---

## 🎮 How to Play & Game Rules

### Game Rules
- 📄 **Paper** beats 🪨 **Stone**
- 🪨 **Stone** beats ✂️ **Scissor**
- ✂️ **Scissor** beats 📄 **Paper**
- *Matching choices result in a draw for that round.*

### How to Play
1. Enter the number of rounds you want to play (1–10).
2. For each round, choose your move:
   - `1`: Paper
   - `2`: Stone
   - `3`: Scissor
3. The computer generates its move automatically, and the round result is evaluated.
4. After all rounds complete, review the final game summary.
5. Enter `Y` to start a new match or `N` to exit.

---

## 🏗️ Project Architecture

This application is structured within a clean single-file setup:

- **`main.cpp`** — Houses game loop logic, input handling, scoring mechanics, and UI presentation functions.

### Core Data Structures
- **`enGameChoice` & `enWinner`:** Enums representing valid moves (`Paper`, `Stone`, `Scissor`) and outcome states (`Player`, `Computer`, `Draw`).
- **`stRoundInfo`:** Structure holding state context for an individual round (round number, player/computer moves, round winner).
- **`stGameResult`:** Structure aggregating overall match metrics (total rounds, win counts, overall game winner).

### Core Functions
- `PlayGame()`: Controls the primary game execution loop.
- `WhoWonTheRound()` & `WhoWonTheGame()`: Encapsulate round and game winner evaluation logic.
- `PrintRoundResult()` & `ShowFinalGameResult()`: Handle console formatting and output rendering.

---

## 🛠️ Requirements

### Requirements
- **OS:** Windows (Uses Windows-specific API calls: `system("cls")` and `system("color ...")`).
- **Compiler:** Any C++ compiler (MSVC, MinGW, GCC).

👨‍💻 Author: Ahm117ad
