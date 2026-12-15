#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>


/*
* @brief 4x4 Tic - Tac - Toe board and game rules where players move pieces
* to align three matching symbols while avoiding illegal moves.
*/
class FourByFourBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    bool has_three_from(int r, int c, int dr, int dc, char s) const;

public:
    FourByFourBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


/*
*@brief AI player using minimax search to evaluate board states and select
* optimal moves for 4x4 Tic - Tac - Toe.
*/
class FourByFourMinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    FourByFourMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};


/*
* @brief Console user interface and player setup for 4x4 Tic-Tac-Toe.
*/
class FourByFourConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourByFourConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};