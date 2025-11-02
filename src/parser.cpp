#include "parser.h"
#include <sstream>
#include <algorithm>
#include <cstdlib>
#include <cctype>

Command Parser::parse(const std::string& input) {
    Command cmd;

    // Tokenize the input
    std::vector<std::string> tokens = tokenize(input);

    // If no tokens, return empty command
    if (tokens.empty()) {
        return cmd;
    }

    // Parse advanced features (redirection, pipes, chaining, background)
    parseAdvancedFeatures(cmd, tokens);

    // If no tokens after feature parsing, return empty command
    if (tokens.empty()) {
        return cmd;
    }

    // First token is the command name
    cmd.name = tokens[0];

    // Remaining tokens are arguments (with environment variable expansion)
    if (tokens.size() > 1) {
        for (size_t i = 1; i < tokens.size(); ++i) {
            cmd.args.push_back(expandEnvVars(tokens[i]));
        }
    }

    // Expand environment variables in command name
    cmd.name = expandEnvVars(cmd.name);

    // Expand in redirects
    if (!cmd.input_redirect.empty()) {
        cmd.input_redirect = expandEnvVars(cmd.input_redirect);
    }
    if (!cmd.output_redirect.empty()) {
        cmd.output_redirect = expandEnvVars(cmd.output_redirect);
    }

    return cmd;
}

std::vector<std::string> Parser::tokenize(const std::string& input) {
    std::vector<std::string> tokens;
    std::istringstream iss(input);
    std::string token;

    // Extract tokens separated by whitespace
    while (iss >> token) {
        // Skip empty tokens (shouldn't happen with >>)
        if (!token.empty()) {
            tokens.push_back(token);
        }
    }

    return tokens;
}

std::string Parser::expandEnvVars(const std::string& str) {
    std::string result;
    size_t pos = 0;

    while (pos < str.length()) {
        if (str[pos] == '$' && pos + 1 < str.length()) {
            // Extract variable name
            size_t start = pos + 1;
            size_t end = start;

            // Variable names consist of alphanumerics and underscores
            while (end < str.length() &&
                   (std::isalnum(str[end]) || str[end] == '_')) {
                end++;
            }

            if (end > start) {
                std::string varName = str.substr(start, end - start);
                const char* value = std::getenv(varName.c_str());

                if (value != nullptr) {
                    result += value;
                } else {
                    // If variable doesn't exist, leave as-is
                    result += "$" + varName;
                }

                pos = end;
            } else {
                result += str[pos];
                pos++;
            }
        } else {
            result += str[pos];
            pos++;
        }
    }

    return result;
}

void Parser::parseAdvancedFeatures(Command& cmd, std::vector<std::string>& tokens) {
    // Process tokens to extract advanced features
    std::vector<std::string> newTokens;

    size_t i = 0;
    while (i < tokens.size()) {
        const std::string& token = tokens[i];

        // Check for output redirection >>
        if (token == ">>" && i + 1 < tokens.size()) {
            cmd.output_redirect = tokens[i + 1];
            cmd.append_output = true;
            i += 2;
            continue;
        }

        // Check for output redirection >
        if (token == ">" && i + 1 < tokens.size()) {
            cmd.output_redirect = tokens[i + 1];
            cmd.append_output = false;
            i += 2;
            continue;
        }

        // Check for input redirection <
        if (token == "<" && i + 1 < tokens.size()) {
            cmd.input_redirect = tokens[i + 1];
            i += 2;
            continue;
        }

        // Check for pipe |
        if (token == "|" && i + 1 < tokens.size()) {
            // For now, just store the rest as pipe_to
            // Full implementation would parse the next command
            std::string piped;
            for (size_t j = i + 1; j < tokens.size(); ++j) {
                if (!piped.empty()) piped += " ";
                piped += tokens[j];
            }
            cmd.pipe_to = piped;
            break;
        }

        // Check for command chaining && and ||
        if ((token == "&&" || token == "||") && i + 1 < tokens.size()) {
            cmd.chain_op = token;
            // Rest of line is next command
            std::string chained;
            for (size_t j = i + 1; j < tokens.size(); ++j) {
                if (!chained.empty()) chained += " ";
                chained += tokens[j];
            }
            // We store it for future parsing - for now just mark it
            break;
        }

        // Check for background execution &
        if (token == "&") {
            cmd.background = true;
            i++;
            continue;
        }

        // Regular argument
        newTokens.push_back(token);
        i++;
    }

    tokens = newTokens;
}
