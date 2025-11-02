#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>

// Represents a parsed command with advanced features
struct Command {
    std::string name;
    std::vector<std::string> args;

    // Advanced features
    std::string input_redirect;    // File for input redirection (<)
    std::string output_redirect;   // File for output redirection (>)
    bool append_output = false;    // Use >> instead of >
    std::string pipe_to;           // Next command in pipe (if present)
    std::string chain_op;          // Operator: "&&" or "||"
    bool background = false;       // Run in background (&)

    bool isEmpty() const {
        return name.empty();
    }
};

class Parser {
public:
    // Parse a raw input string into a Command structure
    static Command parse(const std::string& input);

    // Expand environment variables in a string
    static std::string expandEnvVars(const std::string& str);

private:
    // Tokenize input string into individual tokens
    static std::vector<std::string> tokenize(const std::string& input);

    // Handle advanced features (redirection, pipes, etc.)
    static void parseAdvancedFeatures(Command& cmd, std::vector<std::string>& tokens);
};

#endif // PARSER_H
