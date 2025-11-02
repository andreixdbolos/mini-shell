#include "history.h"

// Static member initialization
std::vector<std::string> History::commands;
const size_t History::MAX_HISTORY_SIZE = 1000;

void History::add(const std::string& command) {
    if (command.empty()) {
        return;  // Don't add empty commands
    }

    commands.push_back(command);

    // Maintain maximum history size
    if (commands.size() > MAX_HISTORY_SIZE) {
        commands.erase(commands.begin());
    }
}

const std::vector<std::string>& History::getAll() {
    return commands;
}

std::string History::get(size_t index) {
    if (index < commands.size()) {
        return commands[index];
    }
    return "";
}

std::vector<std::string> History::getLast(size_t count) {
    std::vector<std::string> result;

    if (commands.empty()) {
        return result;
    }

    size_t start = (commands.size() > count) ? commands.size() - count : 0;

    for (size_t i = start; i < commands.size(); ++i) {
        result.push_back(commands[i]);
    }

    return result;
}

void History::clear() {
    commands.clear();
}

size_t History::size() {
    return commands.size();
}
