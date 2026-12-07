#include "Numerical_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== NumericalBoard ====================

NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, 0) {}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != 0) return false;
    if (num < 1 || num > 9 || used[num]) return false;

    bool is_odd_turn = (n_moves % 2 == 0);
    if ((num % 2 != 0) != is_odd_turn) return false;

    board[x][y] = num;
    used[num] = true;
    n_moves++;
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == 0) return false;

    int num = board[x][y];
    board[x][y] = 0;
    used[num] = false;
    n_moves--;
    return true;
}

bool NumericalBoard::check_sum() const {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0 &&
            board[i][0] + board[i][1] + board[i][2] == 15) return true;

        if (board[0][i] != 0 && board[1][i] != 0 && board[2][i] != 0 &&
            board[0][i] + board[1][i] + board[2][i] == 15) return true;
    }

    if (board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0 &&
        board[0][0] + board[1][1] + board[2][2] == 15) return true;

    if (board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0 &&
        board[0][2] + board[1][1] + board[2][0] == 15) return true;

    return false;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    if (n_moves == 0) return false;

    bool last_move_odd = (n_moves % 2 != 0);
    bool player_is_odd = (player.get_symbol() % 2 != 0);

    return (last_move_odd == player_is_odd) && check_sum();
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    bool wants_odd = (symbol % 2 != 0);

    for (int num = 1; num <= 9; num++) {
        if (used[num] || (num % 2 != 0) != wants_odd) continue;

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columns; j++) {
                if (board[i][j] == 0) {
                    moves.emplace_back(i, j, num);
                }
            }
        }
    }
    return moves;
}

// ==================== NumericalConsoleUI ====================

NumericalConsoleUI::NumericalConsoleUI() : bgf::ConsoleUI<int>(3) {
    player1 = { 1 , 3 , 5 , 7 , 9 };
    player2 = { 2 , 4 , 6 , 8 };
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<int>>, 2> players;


    std::string firstName = prompt_player_name("Player 1 (Odd)");
    bgf::PlayerType firstType = prompt_player_type("Player 1");

    if (firstType == bgf::PlayerType::RANDOM) {
        players[0] = std::make_shared<bgf::RandomPlayer<int>>(firstName, 1);
    }
    else {
        players[0] = std::make_shared<bgf::Player<int>>(firstName, 1, bgf::PlayerType::HUMAN);
    }


    std::string secName = prompt_player_name("Player 2 (Even)");
    bgf::PlayerType secType = prompt_player_type("Player 2");

    if (secType == bgf::PlayerType::RANDOM) {
        players[1] = std::make_shared<bgf::RandomPlayer<int>>(secName, 2);
    }
    else {
        players[1] = std::make_shared<bgf::Player<int>>(secName, 2, bgf::PlayerType::HUMAN);
    }

    return players;

}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {

    std::vector<int>* currentPlayers;
    if (player.get_symbol() == 1) {
        currentPlayers = &player1;
    }
    else {
        currentPlayers = &player2;
    }

    int x, y, num;
    std::cout << "\n" << player.get_name() << " - Available numbers: ";
    for (int n : *currentPlayers) {
        std::cout << n << " ";
    }
    std::cout << "\nEnter row (0-2), col (0-2), and number: ";

    while (!(std::cin >> x >> y >> num) || x < 0 || x > 2 || y < 0 || y > 2 ||
        std::find(currentPlayers->begin(), currentPlayers->end(), num) == currentPlayers->end()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid move! Enter valid row (0-2), col (0-2), and available number: ";
    }

    currentPlayers->erase(std::find(currentPlayers->begin(), currentPlayers->end(), num));
    return bgf::Move<int>(x, y, num);

}