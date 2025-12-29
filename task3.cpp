#include <iostream>

// Global variables to maintain game state
char board[3][3] = { {'1', '2', '3'}, {'4', '5', '6'}, {'7', '8', '9'} };
char current_marker;
int current_player;

// Function to reset the board for a new game
void reset_board() {
    char start_char = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = start_char++;
        }
    }
    current_player = 1;
    current_marker = 'X';
}

// Function to draw the Tic-Tac-Toe board
void draw_board() {
    // ANSI escape code to clear the screen (makes the game look cleaner)
    // If this doesn't work on your specific Windows terminal, just remove this line.
    std::cout << "\033[2J\033[1;1H"; 

    std::cout << "\n   TIC-TAC-TOE GAME   \n";
    std::cout << "Player 1 (X)  -  Player 2 (O)\n\n";

    std::cout << "     |     |     \n";
    std::cout << "  " << board[0][0] << "  |  " << board[0][1] << "  |  " << board[0][2] << "  \n";
    std::cout << "_____|_____|_____\n";
    std::cout << "     |     |     \n";
    std::cout << "  " << board[1][0] << "  |  " << board[1][1] << "  |  " << board[1][2] << "  \n";
    std::cout << "_____|_____|_____\n";
    std::cout << "     |     |     \n";
    std::cout << "  " << board[2][0] << "  |  " << board[2][1] << "  |  " << board[2][2] << "  \n";
    std::cout << "     |     |     \n\n";
}

// Function to check if a player has won
bool check_win() {
    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) return true;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) return true;
    }
    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) return true;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) return true;

    return false;
}

// Function to swap turns between Player 1 and Player 2
void swap_player_and_marker() {
    if (current_marker == 'X') {
        current_marker = 'O';
        current_player = 2;
    } else {
        current_marker = 'X';
        current_player = 1;
    }
}

// Function to place the marker on the board
bool place_marker(int slot) {
    // Convert 1-9 input to grid coordinates (0-2)
    int row = (slot - 1) / 3;
    int col = (slot - 1) % 3;

    // Check if the slot is already occupied (X or O)
    if (board[row][col] != 'X' && board[row][col] != 'O') {
        board[row][col] = current_marker;
        return true;
    } else {
        return false;
    }
}

// Main Game Loop
void game() {
    reset_board();
    int winner = 0;
    int slot;
    int turn_count = 0;

    draw_board(); // Draw initial state

    while (winner == 0 && turn_count < 9) {
        std::cout << "Player " << current_player << "'s turn. Enter slot (1-9): ";
        
        // Input validation
        if (!(std::cin >> slot) || slot < 1 || slot > 9) {
            std::cout << "Invalid input! Please enter a number between 1 and 9.\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        // Try to place marker
        if (place_marker(slot)) {
            turn_count++;
            draw_board(); // Refresh board after valid move

            if (check_win()) {
                winner = current_player;
            } else {
                swap_player_and_marker();
            }
        } else {
            std::cout << "That slot is already taken! Try another one.\n";
        }
    }

    if (winner == 0) {
        std::cout << "It's a draw!\n";
    } else {
        std::cout << "Congratulations! Player " << winner << " wins!\n";
    }
}

int main() {
    char play_again;
    do {
        game();
        std::cout << "\nDo you want to play again? (Y/N): ";
        std::cin >> play_again;
    } while (toupper(play_again) == 'Y');

    std::cout << "Thanks for playing!\n";
    
    // Standard pause for Windows console
    std::cin.ignore();
    std::cin.get();
    
    return 0;
}