#ifndef HISTORY_H
#define HISTORY_H

#include <string>
#include <vector>

class History {
public:
    // Add a command to history
    static void add(const std::string& command);

    // Get all history entries
    static const std::vector<std::string>& getAll();

    // Get a specific history entry by index (0 = oldest)
    static std::string get(size_t index);

    // Get the last N commands
    static std::vector<std::string> getLast(size_t count);

    // Clear all history
    static void clear();

    // Get history size
    static size_t size();

private:
    static std::vector<std::string> commands;
    static const size_t MAX_HISTORY_SIZE;
};

#endif // HISTORY_H
