#include "FiveByFive_Game.h"
#include <iostream>

fbfBoard :: fbfBoard()
	: bgf::Board<char>(5, 5, BLANK) {}

int fbfBoard::count_three_inArow(char symbol) const {
    int count = 0;

for (int i = 0; i < 5; ++i) {
    for (int j = 0; j <= 2; ++j) {
        if (board[i][j] == symbol && board[i][j + 1] == symbol && board[i][j + 2] == symbol)
            count++;
    }
}
for (int i = 0; i <= 2; ++i) {
    for (int j = 0; j < 5; ++j) {
        if (board[i][j] == symbol && board[i + 1][j] == symbol && board[i + 2][j] == symbol)
            count++;
    }
}

for (int i = 0; i <= 2; ++i) {
    for (int j = 0; j <= 2; ++j) {
        if (board[i][j] == symbol && board[i + 1][j + 1] == symbol && board[i + 2][j + 2] == symbol)
            count++;
    }
}


for (int i = 0; i <= 2; ++i) {
    for (int j = 2; j < 5; ++j) {
        if (board[i][j] == symbol && board[i + 1][j - 1] == symbol && board[i + 2][j - 2] == symbol)
            count++;
    }
}

return count;
}

bool fbfBoard::update_board(const bgf::Move<char>& move) {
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
bool fbfBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
bool fbfBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;

    char my_symb = player.get_symbol();
    char opp_symb = (my_symb == 'X') ? 'O' : 'X';

    return count_three_inArow(my_symb) > count_three_inArow(opp_symb);
}

bool fbfBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;

    char my_symb = player.get_symbol();
    char opp_symb = (my_symb == 'X') ? 'O' : 'X';

    return count_three_inArow(my_symb) == count_three_inArow(opp_symb);
}

std::unique_ptr<bgf::Board<char>> fbfBoard::clone() const {
    return make_unique<fbfBoard>(*this);
}

vector<bgf::Move<char>> fbfBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    moves.reserve(24 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

fbfAIplayer::fbfAIplayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char fbfAIplayer::opponent_symbol() const {
    return (get_symbol() == 'X') ? 'O' : 'X';
}

int fbfAIplayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (depth == 2 || sim_board.is_win(self_probe) || sim_board.is_win(opp_probe) || sim_board.is_draw(self_probe)) {
        auto* fbf = dynamic_cast<fbfBoard*>(&sim_board);
        return fbf->count_three_inArow(get_symbol()) - fbf->count_three_inArow(opponent_symbol());
    }
    if (is_maximizing) {
        int best_score = numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> fbfAIplayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    optional<bgf::Move<char>> best_move = std::nullopt;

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


fbfUI::fbfUI()
    : bgf::ConsoleUI<char>(5) {
}

array<shared_ptr<bgf::Player<char>>, 2> fbfUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        
        switch (type) {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return make_shared<fbfAIplayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}


std::optional<bgf::Move<char>>fbfUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        cin.clear();
        cin.ignore(std::numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}