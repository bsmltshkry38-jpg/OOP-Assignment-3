#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

using namespace std;

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
private:
    vector<int> player1;
    vector<int> player2;

public:
    NumericalConsoleUI();

    array<shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};