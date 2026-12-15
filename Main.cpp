#include "BoardGame_Framework.h"
#include "SUS.h"
#include "FourInARow.h"
#include "FiveByFive_Game.h"
#include "Word_Game.h"
#include "Misere.h"
#include "Diamond_Game.h"
#include "FourByFour_Game.h"
#include "Pyramid_Game.h"
#include "Numerical_Game.h"
#include "Memory_Game.h"
#include "Infinity.h"
#include <limits>
#include <memory>
#include <iostream>

/* ------------ Individual Games ------------ */

// SUS
void play_sus() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Four - In - A - Row
void play_fourinarow() {
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// 5 x 5 Tic - Tac - Toe
void play_fivebyfive() {
    auto ui = std::make_shared<fbfUI>();
    auto board = std::make_shared<fbfBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Word Tic - Tac - Toe
void play_word() {
    auto ui = std::make_shared<wordUI>();
    auto board = std::make_shared<wordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Misere Tic - Tac - Toe
void play_misere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Diamond Tic - Tac - Toe
void play_diamond() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// 4 x 4 Tic - Tac - Toe
void play_fourbyfour() {
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Pyramid Tic - Tac - Toe
void play_pyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

/* ------------ Group Games ------------ */

// Numerical Tic - Tac - Toe
void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

// Memory Tic - Tac - Toe
void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// Infinity Tic - Tac - Toe
void play_infinity() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

/*-----------------------------------------------------*/

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "\n------ Individual Games ------\n\n"
            << "1. SUS\n"
            << "2. Four - In - A - Row\n"
            
            << "3. 5 x 5 Tic - Tac - Toe\n"
            << "4. Word Tic - Tac - Toe\n"

            << "5. Misere Tic - Tac - Toe\n"
            << "6. Diamond Tic - Tac - Toe\n"


            << "7. 4 x 4 Tic - Tac - Toe\n"
            << "8. Pyramid Tic - Tac - Toe\n"
            << "\n-------- Group Games ---------\n\n"
            << "9. Numerical Tic - Tac - Toe\n"
            << "10. Memory Tic - Tac - Toe\n"
            << "11. Infinity Tic - Tac - Toe\n"
            << "\n------------------------------\n\n"
            << "0. Exit\n"
            << "\nChoose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
       
        case 1:
            play_sus();
            break;
        case 2:
            play_fourinarow();
            break;

        case 3:
            play_fivebyfive();
            break;
        case 4:
            play_word();
            break;

        case 5:
            play_misere();
            break;
        case 6:
            play_diamond();
            break;

        case 7:
            play_fourbyfour();
            break;
        case 8:
            play_pyramid();
            break;

        case 9:
            play_numerical();
            break;
        case 10:
            play_memory();
            break;
        case 11:
            play_infinity();
            break;

        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}