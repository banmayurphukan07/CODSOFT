#include <iostream>
#include <vector>
#include <string>
#include <limits> // Used for numeric limits in input validation

// Define a structure to hold task details
struct Task {
    std::string description;
    bool is_completed;
};

// Global vector to store our list of tasks
std::vector<Task> task_list;

// Function to add a new task
void add_task() {
    std::cout << "\n--- ADD A NEW TASK ---\n";
    std::cout << "Enter task description: ";
    
    // Clear the input buffer before using getline to avoid skipping input
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::string desc;
    std::getline(std::cin, desc);

    if (!desc.empty()) {
        Task new_task;
        new_task.description = desc;
        new_task.is_completed = false; // Default status is pending
        
        task_list.push_back(new_task);
        std::cout << "Task added successfully!\n";
    } else {
        std::cout << "Task description cannot be empty.\n";
    }
}

// Function to view all tasks
void view_tasks() {
    std::cout << "\n--- YOUR TO-DO LIST ---\n";
    
    if (task_list.empty()) {
        std::cout << "Your list is empty! Add some tasks first.\n";
        return;
    }

    for (size_t i = 0; i < task_list.size(); ++i) {
        // Determine status display: [X] for done, [ ] for pending
        std::string status = task_list[i].is_completed ? "[ Completed ]" : "[ Pending ]";
        
        // Print format: 1. Description - [Status]
        std::cout << (i + 1) << ". " << task_list[i].description << " - " << status << "\n";
    }
}

// Function to mark a task as completed
void mark_completed() {
    view_tasks(); // Show list first so user knows the numbers
    if (task_list.empty()) return;

    std::cout << "\nEnter the number of the task to mark as completed: ";
    int task_num;
    std::cin >> task_num;

    // Validate index (User sees 1-based index, vector uses 0-based)
    if (task_num >= 1 && task_num <= static_cast<int>(task_list.size())) {
        task_list[task_num - 1].is_completed = true;
        std::cout << "Task marked as completed!\n";
    } else {
        std::cout << "Invalid task number.\n";
    }
}

// Function to remove a task
void remove_task() {
    view_tasks(); // Show list first
    if (task_list.empty()) return;

    std::cout << "\nEnter the number of the task to remove: ";
    int task_num;
    std::cin >> task_num;

    if (task_num >= 1 && task_num <= static_cast<int>(task_list.size())) {
        // Use erase() to remove element at specific index
        task_list.erase(task_list.begin() + (task_num - 1));
        std::cout << "Task removed successfully!\n";
    } else {
        std::cout << "Invalid task number.\n";
    }
}

int main() {
    int choice = 0;

    std::cout << "=================================\n";
    std::cout << "      SIMPLE TO-DO MANAGER       \n";
    std::cout << "=================================\n";

    while (choice != 5) {
        std::cout << "\n1. Add Task\n";
        std::cout << "2. View Tasks\n";
        std::cout << "3. Mark Task as Completed\n";
        std::cout << "4. Remove Task\n";
        std::cout << "5. Exit\n";
        std::cout << "Enter your choice: ";
        
        // Input validation loop
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input! Please enter a number.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1: add_task(); break;
            case 2: view_tasks(); break;
            case 3: mark_completed(); break;
            case 4: remove_task(); break;
            case 5: std::cout << "Exiting... Have a productive day!\n"; break;
            default: std::cout << "Invalid choice. Please try again.\n";
        }
    }

    // Keep console open
    std::cin.ignore();
    std::cin.get();
    
    return 0;
}