#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <Memory>
#include <optional>
#include <string>
#include <vector>


/**
*@brief Represents the Pyramid Tic - Tac - Toe board(5 - 3 - 1 layout).
*/
class PyramidBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    PyramidBoard();

    bool in_bounds(int x, int y) const {
        return x >= 0 && x <= 2  && y >= 2 - x && y <= 2 + x;
    }

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<std::vector<char>> get_display_matrix() const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


/**
* @brief AI player using Minimax search for Pyramid Tic-Tac-Toe.
*/
class PyramidMinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    PyramidMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};


/**
* @brief Console user interface for Pyramid Tic-Tac-Toe.
*/
class PyramidConsoleUI : public bgf::ConsoleUI<char> {
public:
    PyramidConsoleUI();

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};