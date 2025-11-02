#include "builtins.h"
#include "history.h"
#include <iostream>
#include <cstdlib>
#include <unistd.h>
#include <string>

bool Builtins::isBuiltin(const std::string& cmd) {
    return cmd == "exit" || cmd == "cd" || cmd == "help" || cmd == "pwd" || cmd == "history" || cmd == "brainrot";
}

int Builtins::execute(const Command& cmd) {
    if (cmd.name == "exit") {
        return builtin_exit(cmd);
    } else if (cmd.name == "cd") {
        return builtin_cd(cmd);
    } else if (cmd.name == "help") {
        return builtin_help(cmd);
    } else if (cmd.name == "pwd") {
        return builtin_pwd(cmd);
    } else if (cmd.name == "history") {
        return builtin_history(cmd);
    } else if (cmd.name == "brainrot") {
        return builtin_brainrot(cmd);
    }

    return -1;  // Not a built-in command
}

int Builtins::builtin_exit(const Command& cmd) {
    // Optional: check for an exit code argument
    int exitCode = 0;

    if (!cmd.args.empty()) {
        try {
            exitCode = std::stoi(cmd.args[0]);
        } catch (...) {
            std::cerr << "Error: exit code must be a number" << std::endl;
            return 1;
        }
    }

    exit(exitCode);
    return 0;  // Never reached
}

int Builtins::builtin_cd(const Command& cmd) {
    const char* path = NULL;

    if (cmd.args.empty()) {
        // No argument: cd to home directory
        path = getenv("HOME");
        if (path == NULL) {
            std::cerr << "Error: HOME environment variable not set" << std::endl;
            return 1;
        }
    } else if (cmd.args.size() == 1) {
        // Change to specified directory
        path = cmd.args[0].c_str();
    } else {
        std::cerr << "Error: cd takes at most one argument" << std::endl;
        return 1;
    }

    if (chdir(path) != 0) {
        std::cerr << "Error: cannot change directory to '" << path << "'" << std::endl;
        return 1;
    }

    return 0;
}

int Builtins::builtin_help([[maybe_unused]] const Command& cmd) {
    std::cout << "Mini Shell - Built-in Commands" << std::endl;
    std::cout << "================================" << std::endl;
    std::cout << "exit [code]     - Exit the shell with optional exit code" << std::endl;
    std::cout << "cd [path]       - Change directory (no path = go to HOME)" << std::endl;
    std::cout << "pwd             - Print working directory" << std::endl;
    std::cout << "help            - Display this help message" << std::endl;
    std::cout << "history         - Display command history" << std::endl;
    std::cout << "brainrot        - Visual animation for when you're overwhelmed" << std::endl;
    std::cout << "\nYou can also run any system command available in your PATH." << std::endl;
    return 0;
}

int Builtins::builtin_pwd([[maybe_unused]] const Command& cmd) {
    char cwd[4096];
    if (getcwd(cwd, sizeof(cwd)) == NULL) {
        std::cerr << "Error: cannot determine current working directory" << std::endl;
        return 1;
    }

    std::cout << cwd << std::endl;
    return 0;
}

int Builtins::builtin_history([[maybe_unused]] const Command& cmd) {
    const auto& historyList = History::getAll();

    if (historyList.empty()) {
        std::cout << "History is empty." << std::endl;
        return 0;
    }

    // Display history with line numbers
    for (size_t i = 0; i < historyList.size(); ++i) {
        std::cout << "  " << (i + 1) << "  " << historyList[i] << std::endl;
    }

    return 0;
}

int Builtins::builtin_brainrot([[maybe_unused]] const Command& cmd) {
    std::cout << "\n";

    // Fun brainrot animation
    const char* spinner[] = {"|", "/", "-", "\\"};
    const char* brainArt[] = {
        "    (o_o)    ",
        "    (o.o)    ",
        "    (o-o)    ",
        "    (0_0)    ",
        "    (●_●)    ",
        "    (◉_◉)    ",
    };

    // Display spinning brain animation
    std::cout << "Engaging Brain Rot Mode..." << std::endl;
    std::cout << std::endl;

    int animationFrame = 0;
    for (int i = 0; i < 20; ++i) {
        animationFrame = i;
        std::cout << "\r  " << spinner[i % 4] << " " << brainArt[i % 6] << " " << spinner[(i + 2) % 4];
        std::cout.flush();
        usleep(150000);  // 150ms delay
    }

    std::cout << "\r                          \r";  // Clear line
    std::cout << std::endl;

    // Funny messages
    const char* messages[] = {
        "Your brain has entered a state of pure entropy...",
        "Synapses are taking a well-deserved vacation...",
        "Cognitive functions: OFFLINE 🌀",
        "The vibes are immaculate, coherence is optional...",
        "Activated the legendary brain smoothie mode...",
        "Consciousness status: SPINNING VIGOROUSLY",
    };

    std::cout << std::endl;
    std::cout << "  ✨ " << messages[animationFrame % 6] << " ✨" << std::endl;
    std::cout << std::endl;

    // ASCII art - brain melting
    std::cout << "        🧠" << std::endl;
    std::cout << "       / | \\" << std::endl;
    std::cout << "      /  |  \\" << std::endl;
    std::cout << "     /   |   \\" << std::endl;
    std::cout << "    ═════════" << std::endl;
    std::cout << std::endl;

    // Recovery message
    std::cout << "  Take a deep breath... you got this! 💪" << std::endl;
    std::cout << "  (Type 'help' if you need a reminder of what you're doing)" << std::endl;
    std::cout << std::endl;

    return 0;
}
