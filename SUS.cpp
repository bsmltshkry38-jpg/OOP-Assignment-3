#include "SUS.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== SUSBoard ====================

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, ' ') {}

int SUSBoard::get_score(char symbol) const {
    return (symbol == 'S') ? score_s : score_u;
}

int SUSBoard::count_sus(int x, int y) const {
    int count = 0;

    if (board[x][0] == 'S' && board[x][1] == 'U' && board[x][2] == 'S') count++;
    if (board[0][y] == 'S' && board[1][y] == 'U' && board[2][y] == 'S') count++;

    if (x == y && board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') count++;
    if (x + y == 2 && board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') count++;

    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != ' ') return false;
    if (sym != 'S' && sym != 'U') return false;

    board[x][y] = sym;
    n_moves++;

    int points = count_sus(x, y);
    if (sym == 'S') score_s += points;
    else score_u += points;

    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == ' ') return false;

    char sym = board[x][y];
    int points = count_sus(x, y);
    if (sym == 'S') score_s -= points;
    else score_u -= points;

    board[x][y] = ' ';
    n_moves--;
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    char s = player.get_symbol();
    char opp = (s == 'S') ? 'U' : 'S';
    return get_score(s) > get_score(opp);
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    char s = player.get_symbol();
    char opp = (s == 'S') ? 'U' : 'S';
    return get_score(s) < get_score(opp);
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    return score_s == score_u;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == ' ') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== SUSMinimaxPlayer ====================

SUSMinimaxPlayer::SUSMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

int SUSMinimaxPlayer::minimax(SUSBoard& sim_board, bool is_maximizing, int alpha, int beta) const {
    char opp = (this->symbol == 'S') ? 'U' : 'S';

    if (sim_board.get_n_moves() == 9) {
        return sim_board.get_score(this->symbol) - sim_board.get_score(opp);
    }

    if (is_maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best = std::max(best, minimax(sim_board, false, alpha, beta));
            sim_board.undo_move(move);
            alpha = std::max(alpha, best);
            if (alpha >= beta) break;
        }
        return best;
    } else {
        int best = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opp)) {
            sim_board.update_board(move);
            best = std::min(best, minimax(sim_board, true, alpha, beta));
            sim_board.undo_move(move);
            beta = std::min(beta, best);
            if (alpha >= beta) break;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> SUSMinimaxPlayer::choose_move() {
    const auto* real_board = static_cast<const SUSBoard*>(this->get_board_ptr());
    if (!real_board) return std::nullopt;

    SUSBoard sim_board(*real_board);
    auto candidates = sim_board.get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board.update_board(move);
        int score = minimax(sim_board, false,
            std::numeric_limits<int>::min(), std::numeric_limits<int>::max());
        sim_board.undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

// ==================== SUSConsoleUI ====================

SUSConsoleUI::SUSConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (type == bgf::PlayerType::AI)
            return std::make_shared<SUSMinimaxPlayer>(name, symbol);

        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1 (S)", 'S'),
        create_player("Player 2 (U)", 'U')
    };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    const auto* b = static_cast<const SUSBoard*>(player.get_board_ptr());
    if (b) {
        std::cout << "\nScores -> S: " << b->get_score('S') << " | U: " << b->get_score('U');
    }

    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}