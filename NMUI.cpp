#include <iostream>
#include <algorithm>
#include "NMUI.h"
using namespace std;

NumericalConsoleUI::NumericalConsoleUI(): bgf::ConsoleUI<int>(3) {
	player1 = { 1 , 3 , 5 , 7 , 9 };
	player2 = { 2 , 4 , 6 , 8 };
}

array<shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    array<shared_ptr<bgf::Player<int>>, 2> players;


    string firstName = prompt_player_name("Player 1 (Odd)");
    bgf::PlayerType firstType = prompt_player_type("Player 1");

    if (firstType == bgf::PlayerType::RANDOM) {
        players[0] = make_shared<bgf::RandomPlayer<int>>(firstName, 1);
    }
    else {
        players[0] = make_shared<bgf::Player<int>>(firstName, 1, bgf::PlayerType::HUMAN);
    }


    string secName = prompt_player_name("Player 2 (Even)");
    bgf::PlayerType secType = prompt_player_type("Player 2");

    if (secType == bgf::PlayerType::RANDOM) {
        players[1] = make_shared<bgf::RandomPlayer<int>>(secName, 2);
    }
    else {
        players[1] = make_shared<bgf::Player<int>>(secName, 2, bgf::PlayerType::HUMAN);
    }

    return players;

}

optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {

    vector<int>* currentPlayers;
    if (player.get_symbol() == 1) {
        currentPlayers = &player1;
    }
    else {
        currentPlayers = &player2;
    }

    int x, y, num;
    cout << "\n" << player.get_name() << " - Available numbers: ";
    for (int n : *currentPlayers) {
        cout << n << " ";
    }
    cout << "\nEnter row (0-2), col (0-2), and number: ";

    while (!(cin >> x >> y >> num) || x < 0 || x > 2 || y < 0 || y > 2 ||
        find(currentPlayers->begin(), currentPlayers->end(), num) == currentPlayers->end()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid move! Enter valid row (0-2), col (0-2), and available number: ";
    }

    currentPlayers->erase(find(currentPlayers->begin(), currentPlayers->end(), num));
    return bgf::Move<int>(x, y, num);

}

