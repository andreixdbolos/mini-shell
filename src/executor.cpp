#include "executor.h"
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <iostream>
#include <cstring>
#include <signal.h>

int Executor::execute(const Command& cmd) {
    if (cmd.isEmpty()) {
        return 0;
    }

    // Handle command chaining first
    if (!cmd.chain_op.empty()) {
        return executeChained(cmd);
    }

    // Handle I/O redirection and pipes
    if (!cmd.input_redirect.empty() || !cmd.output_redirect.empty() || !cmd.pipe_to.empty()) {
        return executeWithRedirection(cmd);
    }

    // Handle background execution
    if (cmd.background) {
        return executeBackground(cmd);
    }

    return executeExternal(cmd);
}

int Executor::executeExternal(const Command& cmd) {
    // Fork a new process
    pid_t pid = fork();

    if (pid < 0) {
        // Fork failed
        std::cerr << "Error: fork() failed" << std::endl;
        return 1;
    } else if (pid == 0) {
        // Child process
        // Build argument array for execvp (NULL-terminated)
        // args[0] = command name, args[1..n] = arguments, args[n+1] = NULL
        const char** args = new const char*[cmd.args.size() + 2];
        args[0] = cmd.name.c_str();

        for (size_t i = 0; i < cmd.args.size(); ++i) {
            args[i + 1] = cmd.args[i].c_str();
        }
        args[cmd.args.size() + 1] = NULL;

        // Execute the command
        // execvp searches PATH automatically
        if (execvp(cmd.name.c_str(), (char* const*)args) == -1) {
            std::cerr << "Error: command '" << cmd.name << "' not found" << std::endl;
            delete[] args;
            exit(1);
        }

        // execvp replaces the process image, so this code won't be reached
        // unless execvp fails
        delete[] args;
    } else {
        // Parent process
        // Wait for child to finish
        int status;
        waitpid(pid, &status, 0);

        // Check if child exited normally
        if (WIFEXITED(status)) {
            return WEXITSTATUS(status);
        } else {
            // Child terminated abnormally
            return 1;
        }
    }

    return 0;
}

bool Executor::commandExists([[maybe_unused]] const std::string& cmd) {
    // For now, we rely on execvp to find the command
    // A more sophisticated implementation could check PATH
    return true;
}

int Executor::executeWithRedirection(const Command& cmd) {
    pid_t pid = fork();

    if (pid < 0) {
        std::cerr << "Error: fork() failed" << std::endl;
        return 1;
    } else if (pid == 0) {
        // Child process - handle redirection
        // Input redirection
        if (!cmd.input_redirect.empty()) {
            int fd = open(cmd.input_redirect.c_str(), O_RDONLY);
            if (fd < 0) {
                std::cerr << "Error: cannot open file '" << cmd.input_redirect << "' for reading" << std::endl;
                exit(1);
            }
            dup2(fd, STDIN_FILENO);
            close(fd);
        }

        // Output redirection
        if (!cmd.output_redirect.empty()) {
            int flags = O_WRONLY | O_CREAT;
            if (cmd.append_output) {
                flags |= O_APPEND;
            } else {
                flags |= O_TRUNC;
            }

            int fd = open(cmd.output_redirect.c_str(), flags, 0644);
            if (fd < 0) {
                std::cerr << "Error: cannot open file '" << cmd.output_redirect << "' for writing" << std::endl;
                exit(1);
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }

        // Execute the command
        const char** args = new const char*[cmd.args.size() + 2];
        args[0] = cmd.name.c_str();
        for (size_t i = 0; i < cmd.args.size(); ++i) {
            args[i + 1] = cmd.args[i].c_str();
        }
        args[cmd.args.size() + 1] = NULL;

        if (execvp(cmd.name.c_str(), (char* const*)args) == -1) {
            std::cerr << "Error: command '" << cmd.name << "' not found" << std::endl;
            delete[] args;
            exit(1);
        }
        delete[] args;
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);

        if (WIFEXITED(status)) {
            return WEXITSTATUS(status);
        } else {
            return 1;
        }
    }

    return 0;
}

int Executor::executeChained(const Command& cmd) {
    // Execute first command
    int result = executeExternal(cmd);

    // Check if we should execute the next command
    if (cmd.chain_op == "&&") {
        // Execute next command only if this one succeeded
        if (result == 0) {
            // Parse and execute next command
            // This is a simplified implementation
            std::cerr << "Note: Command chaining && is recognized but full implementation requires more parsing" << std::endl;
        }
    } else if (cmd.chain_op == "||") {
        // Execute next command only if this one failed
        if (result != 0) {
            std::cerr << "Note: Command chaining || is recognized but full implementation requires more parsing" << std::endl;
        }
    }

    return result;
}

int Executor::executeBackground(const Command& cmd) {
    pid_t pid = fork();

    if (pid < 0) {
        std::cerr << "Error: fork() failed" << std::endl;
        return 1;
    } else if (pid == 0) {
        // Child process - detach from terminal
        setsid();  // Create new session

        // Build argument array
        const char** args = new const char*[cmd.args.size() + 2];
        args[0] = cmd.name.c_str();
        for (size_t i = 0; i < cmd.args.size(); ++i) {
            args[i + 1] = cmd.args[i].c_str();
        }
        args[cmd.args.size() + 1] = NULL;

        // Execute the command
        if (execvp(cmd.name.c_str(), (char* const*)args) == -1) {
            std::cerr << "Error: command '" << cmd.name << "' not found" << std::endl;
            delete[] args;
            exit(1);
        }
        delete[] args;
    } else {
        // Parent process - don't wait for child
        std::cout << "[" << pid << "]" << std::endl;
        return 0;  // Return immediately
    }

    return 0;
}
