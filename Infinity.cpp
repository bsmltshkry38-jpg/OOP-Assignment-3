#include "Infinity.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <random>

// ==================== InfinityBoard ====================

InfinityBoard::InfinityBoard() : bgf::Board<char>(SIZE, SIZE, BLANK) {}

bool InfinityBoard::has_three(char s) const {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s)
            return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s)
            return true;
    }

    if (board[0][0] == s && board[1][1] == s && board[2][2] == s)
        return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s)
        return true;

    return false;
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || sym == BLANK) {
        return false;
    }

    board[x][y] = sym;
    active_moves.push_back(move);
    n_moves++;

    if (active_moves.size() > MAX_MOVES_BEFORE_VANISH) {
        bgf::Move<char> oldest = active_moves.front();
        active_moves.pop_front();
        board[oldest.get_x()][oldest.get_y()] = BLANK;
        erased_moves.push_back(oldest);
    }

    return true;
}

bool InfinityBoard::undo_move(const bgf::Move<char>& move) {
    if (active_moves.empty()) return false;

    bgf::Move<char> last = active_moves.back();
    if (last.get_x() != move.get_x() || last.get_y() != move.get_y() ||
        last.get_symbol() != move.get_symbol()) {
        return false;
    }

    board[last.get_x()][last.get_y()] = BLANK;
    active_moves.pop_back();
    n_moves--;

    if (active_moves.size() < MAX_MOVES_BEFORE_VANISH && !erased_moves.empty()) {
        bgf::Move<char> restored = erased_moves.back();
        erased_moves.pop_back();
        board[restored.get_x()][restored.get_y()] = restored.get_symbol();
        active_moves.push_front(restored);
    }

    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    return false;
}

std::unique_ptr<bgf::Board<char>> InfinityBoard::clone() const {
    return std::make_unique<InfinityBoard>(*this);
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== InfinityConsoleUI ====================

InfinityConsoleUI::InfinityConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
        case bgf::PlayerType::AI:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}