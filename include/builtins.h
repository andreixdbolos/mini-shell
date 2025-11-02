#ifndef BUILTINS_H
#define BUILTINS_H

#include "parser.h"

class Builtins {
public:
    // Check if a command is a built-in command
    static bool isBuiltin(const std::string& cmd);

    // Execute a built-in command
    // Returns 0 on success, non-zero on error
    // Returns -1 if the command is not a built-in
    static int execute(const Command& cmd);

private:
    // Built-in command implementations
    static int builtin_exit(const Command& cmd);
    static int builtin_cd(const Command& cmd);
    static int builtin_help(const Command& cmd);
    static int builtin_pwd(const Command& cmd);
    static int builtin_history(const Command& cmd);
    static int builtin_brainrot(const Command& cmd);
};

#endif // BUILTINS_H
