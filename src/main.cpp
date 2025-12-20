#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <expected>
#include <iostream>

enum class Player : std::uint8_t { X, O };

auto ToStringView(Player player) -> std::string_view {
  switch (player) {
  case Player::X:
    return "X";
  case Player::O:
    return "O";
  }
}

enum class CellState : std::uint8_t { Empty, X, O };

auto ToCellState(Player player) -> CellState {
  switch (player) {
  case Player::X:
    return CellState::X;
  case Player::O:
    return CellState::O;
  }
}

auto ToStringView(CellState state) -> std::string_view {
  switch (state) {
  case CellState::Empty:
    return " ";
  case CellState::X:
    return "X";
  case CellState::O:
    return "O";
  }
}

struct Board {
  std::array<CellState, 9> cells{};
};

enum class GameError {
  UNSPECIFIED = 0,
  INVALID_INPUT = 1,
};

auto ValidateInput(char input) -> std::expected<uint8_t, GameError> {
  if (input < '1' || input > '9') {
    return std::unexpected(GameError::INVALID_INPUT);
  }
  return input - '0';
}

auto RowColToIndex(uint8_t row, uint8_t col) -> uint8_t {
  return row * 3 + col;
}

void Draw(const Board &board) {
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

constexpr std::array<std::array<int, 3>, 8> K_WINNING_PATTERNS = {{// rows
                                                                   {0, 1, 2},
                                                                   {3, 4, 5},
                                                                   {6, 7, 8},
                                                                   // columns
                                                                   {0, 3, 6},
                                                                   {1, 4, 7},
                                                                   {2, 5, 8},
                                                                   // diagonals
                                                                   {0, 4, 8},
                                                                   {2, 4, 6}}};

auto CheckWinner(const Board &board) -> std::optional<Player> {
  // For each pattern, we check if all cells are the same as the first and not
  // empty
  for (const auto &pattern : K_WINNING_PATTERNS) {
    const CellState first_cell = board.cells[pattern[0]];
    if (first_cell != CellState::Empty &&
        first_cell == board.cells[pattern[1]] &&
        first_cell == board.cells[pattern[2]]) {
      return first_cell == CellState::X ? Player::X : Player::O;
    }
  }

  return std::nullopt;
}

// Returns true if the board is full
auto IsFull(const Board &board) -> bool {
  return std::all_of(board.cells.begin(), board.cells.end(),
                     [](CellState cell) { return cell != CellState::Empty; });
}

int main() {
  std::print("Welcome to Tic-Tac-Toe!\n");
  std::print("You're currently playing in pass-and-play mode.\n\n");

  Player current_player = Player::X;
  Board board;
  std::print("Starting board state:\n");
  Draw(board);

  bool game_over{false};
  while (!game_over) {
    std::print("Player {}, it's your turn.\n", ToStringView(current_player));
    std::print("Enter a number between 1 and 9 to place your mark: ");

    // Get the user's input and validate it
    char input{'0'};
    std::cin >> input;

    auto result = ValidateInput(input);
    if (!result) {
      std::print("Invalid input!\n\n");
      continue;
    }

    const uint8_t index = result.value();
    std::print("The user input {}\n\n", index);

    // Place the mark on the board and draw the updated board
    CellState cell_state = ToCellState(current_player);
    board.cells[index - 1] = cell_state;
    Draw(board);

    // Check for win
    if (auto winner = CheckWinner(board)) {
      std::print("Player {} wins!\n", ToStringView(winner.value()));
      game_over = true;
      break;
    }

    // If no one has won, then it's a draw when the board is full
    if (IsFull(board)) {
      std::print("It's a draw!\n");
      game_over = true;
      break;
    }

    // Switch players
    current_player = current_player == Player::X ? Player::O : Player::X;
  }

  return EXIT_SUCCESS;
}
