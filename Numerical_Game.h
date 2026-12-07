#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>


/**
* @brief 3x3 Numerical Tic - Tac - Toe board where players place odd and even
* numbers aiming for a line sum of 15.
*/
class NumericalBoard : public bgf::Board<int> {
private:
    bool used[10] = { false };
    bool check_sum() const;

public:
    NumericalBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;

    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};


/**
*@brief Console user interface and player setup for Numerical Tic - Tac - Toe.
*/
class NumericalConsoleUI : public bgf::ConsoleUI<int> {
private:
    std::vector<int> player1;
    std::vector<int> player2;

public:
    NumericalConsoleUI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};