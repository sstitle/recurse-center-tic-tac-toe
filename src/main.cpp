#include <cstdint>
#include <iostream>
#include <expected>

enum class Player { X, O };

std::string_view ToStringView(Player player) {
    switch (player) {
        case Player::X: return "X";
        case Player::O: return "O";
    }
}

enum class CellState : std::uint8_t { Empty, X, O };

CellState ToCellState(Player player) {
    switch (player) {
        case Player::X: return CellState::X;
        case Player::O: return CellState::O;
    }
}

std::string_view ToStringView(CellState state) {
    switch (state) {
        case CellState::Empty: return " ";
        case CellState::X: return "X";
        case CellState::O: return "O";
    }
}

struct Board {
    std::array<CellState, 9> cells{};
};

enum class GameError {
    UNSPECIFIED = 0,
    INVALID_INPUT = 1,
};

std::expected<uint8_t, GameError> ValidateInput(char input) {
    if (input < '1' || input > '9') {
        return std::unexpected(GameError::INVALID_INPUT);
    }
    return input - '0';
}

uint8_t RowColToIndex(uint8_t row, uint8_t col) {
    return row * 3 + col;
}

std::pair<uint8_t, uint8_t> IndexToRowCol(uint8_t index) {
    return {index / 3, index % 3};
}

void Draw(const Board& board) {
    for (size_t i = 0; i < 3; i++) {
        for (size_t j = 0; j < 3; j++) {
            std::print(" {} ", ToStringView(board.cells[RowColToIndex(i, j)]));
            if (j < 2) {
                std::print("|");
            }
        }
        std::print("\n");
        if (i < 2) {
            std::print("-----------\n");
        }
    }
    std::flush(std::cout);
}

int main() {
    std::print("Welcome to Tic-Tac-Toe!\n");
    std::print("You're currently playing in pass-and-play mode.\n\n");

    Player current_player = Player::X;
    Board board;
    std::print("Starting board state:\n");
    Draw(board);

    bool game_over = false;
    while (!game_over) {

        std::print("Player {}, it's your turn.\n", ToStringView(current_player));
        std::print("Enter a number between 1 and 9 to place your mark: ");
        char input{'0'};
        std::cin >> input;
        auto result = ValidateInput(input);
        if (!result) {
            std::print("Invalid input!\n\n");
            continue;
        }
        uint8_t index = result.value();
        std::print("The user input {}\n\n", index);

        CellState cell_state = ToCellState(current_player);
        board.cells[index - 1] = cell_state;
        Draw(board);
        // Place the mark on the board
        // Check for win or draw
        //
        current_player = current_player == Player::X ? Player::O : Player::X;
    }

    return 0;
}
