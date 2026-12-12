#include "FourByFour_Game.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>

// ==================== FourByFourBoard ====================

FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, BLANK) {
    board[0][0] = 'O'; board[0][1] = 'X'; board[0][2] = 'O'; board[0][3] = 'X';
    board[3][0] = 'X'; board[3][1] = 'O'; board[3][2] = 'X'; board[3][3] = 'O';
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    auto from_x_opt = move.get_from_x();
    auto from_y_opt = move.get_from_y();

    if (!from_x_opt.has_value() || !from_y_opt.has_value()) {
        return false;
    }

    int fx = from_x_opt.value();
    int fy = from_y_opt.value();

    if (!in_bounds(x, y) || board[x][y] != BLANK || !in_bounds(fx, fy) || board[fx][fy] != sym ||
        std::abs(x - fx) + std::abs(y - fy) != 1) {
        return false;
    }

    board[x][y] = sym;
    board[fx][fy] = BLANK;
    ++n_moves;
    return true;
}

bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    auto from_x_opt = move.get_from_x();
    auto from_y_opt = move.get_from_y();

    if (!from_x_opt.has_value() || !from_y_opt.has_value()) {
        return false;
    }

    int fx = from_x_opt.value();
    int fy = from_y_opt.value();

    if (!in_bounds(x, y) || board[x][y] != sym || !in_bounds(fx, fy) || board[fx][fy] != BLANK){
        return false;
    }

    board[fx][fy] = sym;
    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool FourByFourBoard::has_three_from(int r, int c, int dr, int dc, char s) const {
    for (int k = 0; k < 3; ++k) {
        int nr = r + k * dr;
        int nc = c + k * dc;
        if (!in_bounds(nr, nc) || get_cell(nr, nc) != s) {
            return false;
        }
    }
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    const int dirs[4][2] = {
        {0, 1},{1, 0},{1, 1},{1, -1}   
    };

    for (int r = 0; r < get_rows(); ++r) {
        for (int c = 0; c < get_columns(); ++c) {
            for (const auto& d : dirs) {
                if (has_three_from(r, c, d[0], d[1], s)) {
                    return true;
                }
            }
        }
    }
    return false;
}
bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) return false;
    return get_valid_moves(player.get_symbol()).empty() || get_n_moves() >= 50;
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(16);

    int dr[] = {- 1, 1, 0, 0};
    int dc[] = { 0, 0, -1, 1};

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == symbol) {
                for (int d = 0; d < 4; ++d) {
                    int ni = i + dr[d];
                    int nj = j + dc[d];
                    if (in_bounds(ni, nj) && board[ni][nj] == BLANK) {
                        moves.emplace_back(ni, nj, symbol, i, j);
                    }
                }
            }
        }
    }
    return moves;
}

// ==================== FourByFourMinimaxPlayer ====================

FourByFourMinimaxPlayer::FourByFourMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char FourByFourMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FourByFourMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    constexpr int MAX_DEPTH = 4;

    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 100 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 100;
    if (sim_board.is_draw(self_probe) || sim_board.is_draw(opp_probe) || depth >= MAX_DEPTH) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, false);
            sim_board.undo_move(move);
            best_score = std::max(best_score, score);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, true);
            sim_board.undo_move(move);
            best_score = std::min(best_score, score);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> FourByFourMinimaxPlayer::choose_move() {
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
        int score = minimax(*sim_board, 1, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== FourByFourConsoleUI ====================

FourByFourConsoleUI::FourByFourConsoleUI()
    : bgf::ConsoleUI<char>(4) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FourByFourMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int fx, fy, x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")\n";
    
    std::cout << "Enter x and y of the piece you want to move (0 to 3) : ";
    while (!(std::cin >> fx >> fy) || fx < 0 || fx > 3 || fy < 0 || fy > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 3 for the piece: ";
    }

    std::cout << "Enter x and y of the destination cell (0 to 3) : ";
    while (!(std::cin >> x >> y) || x < 0 || x > 3 || y < 0 || y > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 3 for the destination: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol(), fx, fy);
}