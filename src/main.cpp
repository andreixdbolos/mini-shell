#include "parser.h"
#include "executor.h"
#include "builtins.h"
#include "history.h"
#include <iostream>
#include <string>
#include <cstdlib>
#include <signal.h>

// Signal handler for Ctrl+C
void signalHandler(int signum) {
    // Ignore Ctrl+C - don't kill the shell, just show prompt again
    if (signum == SIGINT) {
        std::cout << std::endl;  // New line after ^C
        // Loop will continue and display new prompt
    }
}

void displayPrompt() {
    std::cout << "minishell> ";
    std::cout.flush();
}

int main() {
    std::string input;

    // Register signal handler for Ctrl+C (SIGINT)
    // This allows Ctrl+C to kill the current command, not the shell
    signal(SIGINT, signalHandler);

    // Display welcome message
    std::cout << "Mini Shell - A simple command-line interpreter" << std::endl;
    std::cout << "Type 'help' for available built-in commands, 'exit' to quit" << std::endl;
    std::cout << "Advanced features: env var expansion ($VAR), I/O redirection (>, <, >>), background (&)" << std::endl;
    std::cout << std::endl;

    // Main REPL loop
    while (true) {
        // Display prompt
        displayPrompt();

        // Read user input
        if (!std::getline(std::cin, input)) {
            // EOF detected (Ctrl+D)
            std::cout << std::endl;
            break;
        }

        // Skip empty input
        if (input.empty()) {
            continue;
        }

        // Parse the input
        Command cmd = Parser::parse(input);

        // Skip if command is empty (shouldn't happen after filtering above)
        if (cmd.isEmpty()) {
            continue;
        }

        // Add command to history
        History::add(input);

        // Try to execute as built-in command first
        if (Builtins::isBuiltin(cmd.name)) {
            int result = Builtins::execute(cmd);
            if (result == 0) {
                // Built-in executed successfully, continue loop
                continue;
            } else if (result > 0) {
                // Built-in executed with error
                // Continue loop (error already printed)
                continue;
            }
            // If result < 0, it's not actually a built-in (shouldn't happen)
        }

        // Execute as external command
        Executor::execute(cmd);

        // For debugging, optionally display exit code with:
        // int exitCode = Executor::execute(cmd);
        // std::cout << "Exit code: " << exitCode << std::endl;
    }

    return 0;
}
