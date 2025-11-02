#ifndef EXECUTOR_H
#define EXECUTOR_H

#include "parser.h"
#include <string>

class Executor {
public:
    // Execute a parsed command
    // Returns the exit status of the command
    static int execute(const Command& cmd);

private:
    // Check if PATH environment variable is set and accessible
    static bool commandExists(const std::string& cmd);

    // Use fork/execvp to execute external commands
    static int executeExternal(const Command& cmd);

    // Handle I/O redirection and pipes
    static int executeWithRedirection(const Command& cmd);

    // Handle command chaining (&&, ||)
    static int executeChained(const Command& cmd);

    // Handle background execution
    static int executeBackground(const Command& cmd);
};

#endif // EXECUTOR_H
