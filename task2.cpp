#include <iostream>

int main() {
    double num1, num2;
    char operation;
    char play_again;

    std::cout << "====================================\n";
    std::cout << "      SIMPLE CONSOLE CALCULATOR     \n";
    std::cout << "====================================\n";

    do {
        // Get the first number
        std::cout << "\nEnter first number: ";
        while (!(std::cin >> num1)) {
            // Simple validation to prevent crashes if text is entered
            std::cout << "Invalid input. Please enter a number: ";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }

        // Get the operation
        std::cout << "Enter operation (+, -, *, /): ";
        std::cin >> operation;

        // Get the second number
        std::cout << "Enter second number: ";
        while (!(std::cin >> num2)) {
            std::cout << "Invalid input. Please enter a number: ";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }

        std::cout << "\nResult: ";

        // Perform the calculation based on the operator
        switch (operation) {
            case '+':
                std::cout << num1 << " + " << num2 << " = " << (num1 + num2) << "\n";
                break;

            case '-':
                std::cout << num1 << " - " << num2 << " = " << (num1 - num2) << "\n";
                break;

            case '*':
                std::cout << num1 << " * " << num2 << " = " << (num1 * num2) << "\n";
                break;

            case '/':
                // Crucial check: Division by zero is undefined
                if (num2 != 0) {
                    std::cout << num1 << " / " << num2 << " = " << (num1 / num2) << "\n";
                } else {
                    std::cout << "Error! Division by zero is not allowed.\n";
                }
                break;

            default:
                std::cout << "Invalid operation! Please use +, -, *, or /.\n";
                break;
        }

        // Ask user if they want to calculate another set of numbers
        std::cout << "------------------------------------\n";
        std::cout << "Do you want to perform another calculation? (Y/N): ";
        std::cin >> play_again;

    } while (toupper(play_again) == 'Y');

    std::cout << "\nExiting Calculator. Goodbye!\n";
    
    // Keep console open
    std::cin.ignore();
    std::cin.get();

    return 0;
}