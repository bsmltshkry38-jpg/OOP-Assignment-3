#include "Word_Game.h"
#include <iostream>
#include <fstream>
#include <algorithm>
using namespace std;

wordBoard::wordBoard() : bgf::Board<char>(3, 3, BLANK) {
    ifstream file("dic.txt");
    string word;
    while (file >> word) {
        if (word.length() == 3) {
            for (char& c : word) {
                c = static_cast<char>(toupper(c));
            }
            dictionary.insert(word);
        }
    }
}
bool wordBoard::is_valid_word(const string& word) const {
    return dictionary.find(word) != dictionary.end();
}

bool wordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = static_cast<char>(toupper(move.get_symbol()));

    if (!in_bounds(x, y) || board[x][y] != BLANK || !isalpha(letter)) {
        return false;
    }

    board[x][y] = letter;
    n_moves++;
    return true;
}

bool wordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    n_moves--;
    return true;
}

bool wordBoard::is_win(const bgf::Player<char>& player) const {
    auto check_line = [&](char a, char b, char c) -> bool {
        if (a == BLANK || b == BLANK || c == BLANK) return false;
        string w = { a, b, c };
        return is_valid_word(w);
        };

    for (int i = 0; i < 3; ++i) {
        if (check_line(board[i][0], board[i][1], board[i][2])) return true; 
        if (check_line(board[0][i], board[1][i], board[2][i])) return true; 
    }

    if (check_line(board[0][0], board[1][1], board[2][2])) return true; 
    if (check_line(board[0][2], board[1][1], board[2][0])) return true; 

    return false;
}

bool wordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

unique_ptr<bgf::Board<char>> wordBoard::clone() const {
    return make_unique<wordBoard>(*this);
}

vector<bgf::Move<char>> wordBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == BLANK) {
                for (char c = 'A'; c <= 'Z'; ++c) {
                    moves.emplace_back(i, j, c);
                }
            }
        }
    }
    return moves;
}
wordAIplayer::wordAIplayer(string name, char symbol) : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI) {}

char wordAIplayer::opponent_symbol() const {
    return (get_symbol() == '1') ? '2' : '1';
}

int wordAIplayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);

    if (sim_board.is_win(self_probe)) {
        return is_maximizing ? (depth - 10) : (10 - depth);
    }
    if (depth == 2 || sim_board.is_draw(self_probe)) {
        return 0;
    }

    if (is_maximizing) {
        int best_score = numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
            if (best_score > 0) break;
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
            if (best_score < 0) break;
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> wordAIplayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return nullopt;

    unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    optional<bgf::Move<char>> best_move = nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
        if (best_score > 0) break;
    }

    return best_move;
}
wordUI::wordUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> wordUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return make_shared<wordAIplayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

optional<bgf::Move<char>> wordUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    while (true) {
        cout << player.get_name() << " (" << player.get_symbol() << "), enter row (0-2), column (0-2), and a letter: ";
        if (cin >> x >> y >> letter) {
            return bgf::Move<char>(x, y, static_cast<char>(std::toupper(letter)));
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers (0-2) and a letter.\n";
    }
}