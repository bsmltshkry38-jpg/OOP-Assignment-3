#include "Pyramid_Game.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>

// ==================== PyramidBoard ====================

PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, BLANK) {
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c <= columns - 3; ++c) {
            if (in_bounds(r, c) && in_bounds(r, c + 1) && in_bounds(r, c + 2) &&
                board[r][c] == s && board[r][c + 1] == s && board[r][c + 2] == s) {
                return true;
            }
        }
    }

    if (board[0][2] == s && board[1][2] == s && board[2][2] == s) {
        return true;
    }

    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) {
        return true;
    }
    if (board[0][2] == s && board[1][3] == s && board[2][4] == s) {
        return true;
    }

    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<std::vector<char>> PyramidBoard::get_display_matrix() const {
    std::vector<std::vector<char>> display = board;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (!in_bounds(i, j)) {
                display[i][j] = ' ';
            }
        }
    }
    return display;
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (in_bounds(i, j) && board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== PyramidMinimaxPlayer ====================

PyramidMinimaxPlayer::PyramidMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char PyramidMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int PyramidMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> PyramidMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== PyramidConsoleUI ====================

PyramidConsoleUI::PyramidConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}
void PyramidConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;

    const int rows = static_cast<int>(matrix.size());
    const int cols = static_cast<int>(matrix[0].size());
    const int mid = cols / 2; 

    const int col_width = 4;

    std::cout << "\n      ";
    for (int j = 0; j < cols; ++j) {
        std::cout << std::setw(col_width) << j;
    }
    std::cout << "\n";

    auto print_separator = [&](int row_idx) {
        std::cout << "      ";
        int start_col = mid - row_idx;
        int span_cols = 2 * row_idx + 1;
        std::cout << std::string(start_col * col_width, ' ');
        std::cout << " " << std::string(span_cols * col_width - 1, '-') << " \n";
        };

    for (int i = 0; i < rows; ++i) {
        print_separator(i);

        std::cout << "  " << std::setw(2) << i << "  ";

        int start_col = mid - i;
        std::cout << std::string(start_col * col_width, ' ');

        for (int j = 0; j < cols; ++j) {
            if (std::abs(j - mid) <= i) {
                char cell = (matrix[i][j] == '\0') ? ' ' : matrix[i][j];
                std::cout << "| " << cell << " ";
            }
        }
        std::cout << "|\n";
    }

    print_separator(rows - 1);
    std::cout << "\n";
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<PyramidMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x (0 to 2) and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers: x between (0 and 2) and y between (0 and 4): ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}