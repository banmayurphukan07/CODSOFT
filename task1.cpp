#include <iostream>
#include <cstdlib> // For rand() and srand()
#include <ctime>   // For time()

// Function to handle the actual game logic
void start_game() {
    // Generate a random number between 1 and 100
    // We don't seed here anymore; we do it once in main()
    int secret_number = (std::rand() % 100) + 1;
    int player_guess = 0;
    int attempts_count = 0;

    std::cout << "\n======================================\n";
    std::cout << "   WELCOME TO THE NUMBER GUESSING GAME   \n";
    std::cout << "======================================\n";
    std::cout << "I have selected a number between 1 and 100.\n";
    std::cout << "Can you guess what it is?\n\n";

    // Inner loop: Runs until the user guesses correctly
    do {
        std::cout << "Enter your guess: ";
        
        // Input validation: Ensure the user enters a valid integer
        if (!(std::cin >> player_guess)) {
            std::cout << "Invalid input! Please enter a numeric value.\n";
            std::cin.clear(); // Clear error flag
            std::cin.ignore(10000, '\n'); // Discard bad input
            continue; 
        }

        attempts_count++;

        if (player_guess > secret_number) {
            std::cout << "Too high! Try a lower number.\n";
        } 
        else if (player_guess < secret_number) {
            std::cout << "Too low! Try a higher number.\n";
        } 
        else {
            std::cout << "\n--------------------------------------\n";
            std::cout << "Congratulations! You found it!\n";
            std::cout << "The number was: " << secret_number << "\n";
            std::cout << "You guessed it in " << attempts_count << " attempts.\n";
            std::cout << "--------------------------------------\n";
        }

    } while (player_guess != secret_number);
}

int main() {
    // Seed the random generator once at the start of the program
    std::srand(static_cast<unsigned int>(std::time(0)));

    char user_choice;

    // Outer loop: Controls the "Play Again" feature
    do {
        start_game();

        std::cout << "\nWould you like to play again? (Y/N): ";
        std::cin >> user_choice;

        // Use toupper to handle both 'y' and 'Y' inputs
    } while (toupper(user_choice) == 'Y');

    std::cout << "\nThanks for playing! Goodbye.\n";

    // Keep terminal open (optional, standard for Windows console apps)
    std::cout << "Press Enter to exit...";
    std::cin.ignore();
    std::cin.get();

    return 0;
}