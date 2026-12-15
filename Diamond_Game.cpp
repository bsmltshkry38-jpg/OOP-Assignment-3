#include "Diamond_Game.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>

// ==================== DiamondBoard ====================

bool DiamondBoard::is_playable(int r, int c) {
    return std::abs(r - 3) + std::abs(c - 3) <= 3;   // diamond = Manhattan distance <= 3 from center
}

DiamondBoard::DiamondBoard() : bgf::Board<char>(SIZE, SIZE, BLANK) {
    for (int r = 0; r < SIZE; ++r)
        for (int c = 0; c < SIZE; ++c)
            if (!is_playable(r, c)) board[r][c] = INVALID;
}

// '#' cells are never BLANK, so they are rejected automatically.
bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK || board[x][y] == INVALID) return false;
    board[x][y] = BLANK;
    --n_moves;
    return true;
}

// Longest streak of symbol s going in direction (dr, dc).
int DiamondBoard::longest_run(char s, int dr, int dc) const {
    int best = 0;
    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            int len = 0, rr = r, cc = c;
            while (in_bounds(rr, cc) && board[rr][cc] == s) {
                ++len;
                rr += dr;
                cc += dc;
            }
            best = std::max(best, len);
        }
    }
    return best;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    // horizontal, vertical, diagonal, anti-diagonal
    const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

    int run[4];
    for (int d = 0; d < 4; ++d) run[d] = longest_run(s, dirs[d][0], dirs[d][1]);

    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            if (i != j && run[i] >= SHORT_LINE && run[j] >= LONG_LINE)
                return true;
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == TOTAL_CELLS && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(TOTAL_CELLS - n_moves);
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK) moves.emplace_back(i, j, symbol);
    return moves;
}

// ==================== DiamondSmartPlayer ====================

DiamondSmartPlayer::DiamondSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char DiamondSmartPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

std::optional<bgf::Move<char>> DiamondSmartPlayer::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim = board->clone();
    if (!sim) return std::nullopt;

    std::vector<bgf::Move<char>> moves = sim->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    bgf::Player<char> me(name, symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    // 1) Can I win right now?
    for (const auto& m : moves) {
        sim->update_board(m);
        bool wins = sim->is_win(me);
        sim->undo_move(m);
        if (wins) return m;
    }

    // 2) Would the opponent win by playing in this cell? Then take it.
    for (const auto& m : moves) {
        bgf::Move<char> theirs(m.get_x(), m.get_y(), opponent_symbol());
        sim->update_board(theirs);
        bool they_win = sim->is_win(opp);
        sim->undo_move(theirs);
        if (they_win) return m;
    }

    // 3) Center, else random.
    for (const auto& m : moves)
        if (m.get_x() == 3 && m.get_y() == 3) return m;

    std::uniform_int_distribution<int> dist(0, static_cast<int>(moves.size()) - 1);
    return moves[dist(rng)];
}

// ==================== DiamondConsoleUI ====================

DiamondConsoleUI::DiamondConsoleUI() : bgf::ConsoleUI<char>(2) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        switch (prompt_player_type(label)) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DiamondSmartPlayer>(name, symbol);
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };
    return { create_player("Player X", 'X'), create_player("Player O", 'O') };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 6, inside the diamond): ";
    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}