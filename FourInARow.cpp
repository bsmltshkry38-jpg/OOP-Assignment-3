#include "FourInARow.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== FourInARowBoard ====================

FourInARowBoard::FourInARowBoard() : bgf::Board<char>(6, 7, ' ') {}

int FourInARowBoard::lowest_empty_row(int col) const {
    if (col < 0 || col >= columns) return -1;
    for (int r = rows - 1; r >= 0; r--) {
        if (board[r][col] == ' ') return r;
    }
    return -1;
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != ' ') return false;
    if (x != rows - 1 && board[x + 1][y] == ' ') return false;

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool FourInARowBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == ' ') return false;
    if (x != 0 && board[x - 1][y] != ' ') return false;

    board[x][y] = ' ';
    n_moves--;
    return true;
}

bool FourInARowBoard::has_four(char s) const {
    int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns; c++) {
            for (int d = 0; d < 4; d++) {
                bool match = true;
                for (int k = 0; k < 4; k++) {
                    int rr = r + dirs[d][0] * k;
                    int cc = c + dirs[d][1] * k;
                    if (!in_bounds(rr, cc) || board[rr][cc] != s) {
                        match = false;
                        break;
                    }
                }
                if (match) return true;
            }
        }
    }
    return false;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    return has_four(player.get_symbol());
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == rows * columns && !has_four(player.get_symbol());
}

std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
    return std::make_unique<FourInARowBoard>(*this);
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    int order[7] = { 3, 2, 4, 1, 5, 0, 6 };

    for (int i = 0; i < 7; i++) {
        int c = order[i];
        int r = lowest_empty_row(c);
        if (r >= 0) moves.emplace_back(r, c, symbol);
    }
    return moves;
}

// ==================== FourInARowMinimaxPlayer ====================

FourInARowMinimaxPlayer::FourInARowMinimaxPlayer(std::string name, char symbol, int depth)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI), max_depth(depth) {}

int FourInARowMinimaxPlayer::evaluate(const FourInARowBoard& b) const {
    const auto& m = b.get_board_matrix();
    char me = this->symbol;
    char opp = (me == 'X') ? 'O' : 'X';
    int score = 0;

    for (int r = 0; r < 6; r++) {
        if (m[r][3] == me) score += 3;
        else if (m[r][3] == opp) score -= 3;
    }

    int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 7; c++) {
            for (int d = 0; d < 4; d++) {
                int mine = 0, theirs = 0;
                bool inside = true;
                for (int k = 0; k < 4; k++) {
                    int rr = r + dirs[d][0] * k;
                    int cc = c + dirs[d][1] * k;
                    if (rr < 0 || rr >= 6 || cc < 0 || cc >= 7) {
                        inside = false;
                        break;
                    }
                    if (m[rr][cc] == me) mine++;
                    else if (m[rr][cc] == opp) theirs++;
                }
                if (!inside) continue;

                if (mine > 0 && theirs == 0) {
                    if (mine == 3) score += 5;
                    else if (mine == 2) score += 2;
                }
                else if (theirs > 0 && mine == 0) {
                    if (theirs == 3) score -= 4;
                    else if (theirs == 2) score -= 2;
                }
            }
        }
    }
    return score;
}

int FourInARowMinimaxPlayer::minimax(FourInARowBoard& b, int depth, int alpha, int beta, bool is_maximizing) const {
    char opp = (this->symbol == 'X') ? 'O' : 'X';

    if (b.has_four(this->symbol)) return 1000000 + depth;
    if (b.has_four(opp)) return -1000000 - depth;
    if (b.get_n_moves() == 42) return 0;
    if (depth == 0) return evaluate(b);

    char mover = is_maximizing ? this->symbol : opp;
    auto moves = b.get_valid_moves(mover);

    if (is_maximizing) {
        int best = -1000000000;
        for (const auto& move : moves) {
            b.update_board(move);
            best = std::max(best, minimax(b, depth - 1, alpha, beta, false));
            b.undo_move(move);
            alpha = std::max(alpha, best);
            if (alpha >= beta) break;
        }
        return best;
    }
    else {
        int best = 1000000000;
        for (const auto& move : moves) {
            b.update_board(move);
            best = std::min(best, minimax(b, depth - 1, alpha, beta, true));
            b.undo_move(move);
            beta = std::min(beta, best);
            if (alpha >= beta) break;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> FourInARowMinimaxPlayer::choose_move() {
    const auto* real_board = static_cast<const FourInARowBoard*>(this->get_board_ptr());
    if (!real_board) return std::nullopt;

    FourInARowBoard sim_board(*real_board);
    auto candidates = sim_board.get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = -1000000001;
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board.update_board(move);
        int score = minimax(sim_board, max_depth - 1, -1000000000, 1000000000, false);
        sim_board.undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

// ==================== FourInARowConsoleUI ====================

FourInARowConsoleUI::FourInARowConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (type == bgf::PlayerType::AI)
            return std::make_shared<FourInARowMinimaxPlayer>(name, symbol);

        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), choose a column (0 to 6): ";

    while (!(std::cin >> col) || col < 0 || col > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter a number between 0 and 6: ";
    }

    const auto* b = static_cast<const FourInARowBoard*>(player.get_board_ptr());
    if (!b) return std::nullopt;

    int row = b->lowest_empty_row(col);
    if (row < 0) {
        std::cout << "That column is full.\n";
        return std::nullopt;
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}